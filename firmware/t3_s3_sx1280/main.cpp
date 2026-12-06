#include <Arduino.h>
#include <SPI.h>
#include <RadioLib.h>

namespace {

// LILYGO T3-S3 SX1280 V1.2/V1.3 pin map.
// Confirm the physical board is the SX1280 2.4 GHz variant before use.
constexpr int kRadioCs = 7;
constexpr int kRadioDio1 = 9;
constexpr int kRadioReset = 8;
constexpr int kRadioBusy = 36;
constexpr int kRadioSck = 5;
constexpr int kRadioMiso = 3;
constexpr int kRadioMosi = 6;

constexpr float kFrequencyMhz = 2440.0F;
constexpr uint16_t kBitRateKbps = 650;
constexpr uint8_t kCodingRate = 3;  // RadioLib: FLRC coding rate 3/4.
constexpr int8_t kOutputPowerDbm = 0;
constexpr uint16_t kPreambleBits = 16;
uint8_t kSyncWord[4] = {0x2D, 0x01, 0x4B, 0x1D};
constexpr size_t kMaxPayloadLength = 127;

SX1280 radio = new Module(kRadioCs, kRadioDio1, kRadioReset, kRadioBusy, SPI);

volatile bool g_packetReceived = false;
volatile bool g_packetSent = false;
uint32_t g_sequence = 0;
bool g_radioReady = false;
bool g_transmitting = false;

void onPacketReceived() {
  g_packetReceived = true;
}

void onPacketSent() {
  g_packetSent = true;
}

void printRadioError(const char* operation, int16_t state) {
  Serial.print(operation);
  Serial.print(" failed; RadioLib status = ");
  Serial.println(state);
}

bool startListening() {
  const int16_t state = radio.startReceive();
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("startReceive", state);
    return false;
  }
  return true;
}

void handleReceivedPacket() {
  g_packetReceived = false;

  const size_t packetLength = radio.getPacketLength();
  if (packetLength < 6 || packetLength > kMaxPayloadLength) {
    Serial.print("Rejected packet length: ");
    Serial.println(packetLength);
    radio.finishReceive();
    startListening();
    return;
  }

  uint8_t payload[kMaxPayloadLength] = {};
  const int16_t state = radio.readData(payload, packetLength);
  if (state == RADIOLIB_ERR_NONE) {
    Serial.print("RX ");
    Serial.print(packetLength);
    Serial.print(" bytes, RSSI ");
    Serial.print(radio.getRSSI());
    Serial.println(" dBm");
    Serial.write(payload, packetLength);
    Serial.println();
  } else {
    printRadioError("readData (packet may have failed CRC)", state);
  }

  radio.finishReceive();
  startListening();
}

void handleTransmitComplete() {
  g_packetSent = false;
  g_transmitting = false;
  const int16_t state = radio.finishTransmit();
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("finishTransmit", state);
  } else {
    Serial.println("TX complete");
  }
  startListening();
}

void transmitDiagnosticPacket() {
  if (!g_radioReady || g_transmitting || g_packetSent || g_packetReceived) {
    Serial.println("Radio is not ready for a new transmission.");
    return;
  }

  radio.standby();

  char payload[48] = {};
  const int length = snprintf(payload, sizeof(payload),
                              "NOTORYX-FLRC-PING:%lu",
                              static_cast<unsigned long>(g_sequence++));
  if (length <= 0 || static_cast<size_t>(length) >= sizeof(payload)) {
    Serial.println("Could not format diagnostic packet.");
    startListening();
    return;
  }

  const int16_t state = radio.startTransmit(
      reinterpret_cast<const uint8_t*>(payload), static_cast<size_t>(length));
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("startTransmit", state);
    g_transmitting = false;
    startListening();
    return;
  }

  g_transmitting = true;
  Serial.print("TX started: ");
  Serial.println(payload);
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(250);
  Serial.println();
  Serial.println("NOTORYX FLRC — LILYGO T3-S3 SX1280 bring-up");
  Serial.println("Receive is enabled after initialization.");
  Serial.println("Type 't' in the serial monitor to send one test packet.");
  Serial.println("Connect the correct antenna and verify local RF rules before TX.");

  SPI.begin(kRadioSck, kRadioMiso, kRadioMosi, kRadioCs);

  int16_t state = radio.beginFLRC(
      kFrequencyMhz, kBitRateKbps, kCodingRate, kOutputPowerDbm,
      kPreambleBits, RADIOLIB_SHAPING_0_5);
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("beginFLRC", state);
    return;
  }

  state = radio.setSyncWord(kSyncWord, sizeof(kSyncWord));
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("setSyncWord", state);
    return;
  }

  state = radio.setCRC(2);
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("setCRC", state);
    return;
  }

  state = radio.setEncoding(RADIOLIB_ENCODING_NRZ);
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("setEncoding", state);
    return;
  }

  state = radio.variablePacketLengthMode(kMaxPayloadLength);
  if (state != RADIOLIB_ERR_NONE) {
    printRadioError("variablePacketLengthMode", state);
    return;
  }

  radio.setPacketReceivedAction(onPacketReceived);
  radio.setPacketSentAction(onPacketSent);

  g_radioReady = startListening();
  if (g_radioReady) {
    Serial.println("SX1280 FLRC initialized; listening.");
  }
}

void loop() {
  if (g_packetReceived) {
    handleReceivedPacket();
  }

  if (g_packetSent) {
    handleTransmitComplete();
  }

  while (Serial.available() > 0) {
    const char command = static_cast<char>(Serial.read());
    if (command == 't' || command == 'T') {
      transmitDiagnosticPacket();
    }
  }

  delay(2);
}

# LILYGO T3-S3 SX1280 Bring-up Target

## Target identity

This experimental target is specifically for the **LILYGO T3-S3 fitted with the SX1280 2.4 GHz radio**. T3-S3 product variants also exist with SX1262, SX1276, or SX1278 radios. Those variants are not compatible with this firmware target.

LILYGO documents the SX1280 pin map as follows:

| Signal | ESP32-S3 GPIO |
|---|---:|
| SPI SCK | 5 |
| SPI MISO | 3 |
| SPI MOSI | 6 |
| Radio NSS / CS | 7 |
| Radio RESET | 8 |
| Radio DIO1 / IRQ | 9 |
| Radio BUSY | 36 |

The SX1280 is a 2.4 GHz transceiver. The vendor documents a 2400–2500 MHz device frequency range and FLRC bit rates from 260 to 1300 kbps. This is a hardware capability statement, not authorization to transmit across that entire range.

## Firmware target

The PlatformIO environment is:

```sh
pio run -e t3_s3_sx1280
pio device monitor -b 115200
```

The target uses the generic ESP32-S3 DevKit board definition for the MCU toolchain and explicitly supplies the T3-S3 radio SPI/GPIO mapping in firmware. It does not imply that all generic ESP32-S3 boards are supported.

## Current diagnostic behavior

On boot, the firmware:

1. Initializes SPI using the documented T3-S3 SX1280 pins.
2. Initializes FLRC at 2440 MHz, 650 kbps, coding rate 3/4, 16-bit preamble, and 0 dBm requested radio output power.
3. Configures a four-byte sync word, two-byte CRC, NRZ encoding, and variable packet length up to 127 bytes.
4. Enters receive mode and reports received payloads and RSSI over USB serial.
5. Sends one diagnostic packet only after the operator types `t` in the serial monitor.

The sketch is a radio bring-up diagnostic, not a mesh node, repeater, gateway, or MeshCore transport implementation.

## Bench procedure

1. Verify the board's radio marking and purchase variant. It must be SX1280.
2. Attach the correct 2.4 GHz antenna before powering or transmitting.
3. Build and flash the `t3_s3_sx1280` environment.
4. Open the serial monitor at 115200 baud on each test device.
5. Confirm both devices report successful SX1280 FLRC initialization.
6. Keep one device listening and type `t` on the other.
7. Record received bytes, RSSI, CRC/read errors, and missed packets.
8. Reverse the direction and repeat.

Do not run sustained or unattended transmission tests. Select a channel and operating configuration appropriate to the jurisdiction, antenna, installation, and applicable power/EIRP limits before transmitting. The initial 2440 MHz / 0 dBm settings are conservative development defaults, not a regulatory compliance determination.

## Known limitations

- No physical SX1280 device has yet been tested by the project maintainer.
- PlatformIO compilation verifies source/toolchain compatibility only; it does not verify RF behavior or the exact assembled board.
- The sketch uses RadioLib's interrupt-driven packet callbacks, but no timing, range, throughput, or reliability claims are made.
- No MeshCore packet framing, routing, identity, encryption, repeater, or gateway behavior is implemented here.
- The selected T3-S3 target is single-radio. It is not a simultaneous LoRa-to-FLRC gateway.

## Primary references

- [LILYGO T3-S3 SX1280 hardware documentation](https://github.com/Xinyuan-LILYGO/LilyGo-LoRa-Series/blob/master/docs/en/t3_s3_sx1280/t3_s3_sx1280_hw.md)
- [RadioLib SX1280 API](https://jgromes.github.io/RadioLib/class_s_x1280.html)
- [RadioLib FLRC configuration reference](https://github.com/jgromes/RadioLib/wiki/Default-configuration)

#include "support/mock_flrc_radio.hpp"

#include <array>
#include <cstdlib>
#include <cstdint>
#include <iostream>

using notoryx::flrc::FlrcProfile;
using notoryx::flrc::RadioResult;
using notoryx::flrc::RadioState;
using notoryx::flrc::test::MockFlrcRadio;

namespace {
int failures = 0;

void expect(bool condition, const char* name) {
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}

void test_initialization_and_state_transitions() {
    MockFlrcRadio radio;
    expect(radio.state() == RadioState::Uninitialized, "initial state");
    expect(radio.start_receive() == RadioResult::NotInitialized,
           "receive before begin rejected");
    expect(radio.begin(FlrcProfile{}) == RadioResult::Ok, "valid profile begins");
    expect(radio.state() == RadioState::Standby, "begin enters standby");
    expect(radio.start_receive() == RadioResult::Ok, "receive starts");
    expect(radio.state() == RadioState::Receiving, "receiving state reported");
    expect(radio.standby() == RadioResult::Ok, "standby stops receive");
    expect(radio.state() == RadioState::Standby, "standby state reported");
    expect(radio.sleep() == RadioResult::Ok, "sleep succeeds from standby");
    expect(radio.state() == RadioState::Sleeping, "sleep state reported");
}

void test_transmit_copies_input_and_completes_asynchronously() {
    MockFlrcRadio radio;
    radio.begin(FlrcProfile{});
    std::array<std::uint8_t, 6> payload{{1, 2, 3, 4, 5, 6}};
    expect(radio.start_transmit(payload.data(), payload.size()) == RadioResult::Ok,
           "transmit starts");
    expect(radio.state() == RadioState::Transmitting, "transmitting state reported");
    payload.fill(0xEE);
    expect(radio.last_transmit_length() == 6, "transmit length retained");
    bool copied = true;
    for (std::size_t i = 0; i < 6; ++i) {
        copied = copied && radio.last_transmitted_payload()[i] == i + 1;
    }
    expect(copied, "driver copied transmit buffer before returning");
    expect(radio.start_transmit(payload.data(), payload.size()) == RadioResult::Busy,
           "second transmit rejected while busy");
    expect(radio.complete_transmit(), "simulated TX completion accepted");
    expect(radio.state() == RadioState::Standby, "TX completion returns to standby");
}

void test_receive_preserves_packet_when_destination_is_too_small() {
    MockFlrcRadio radio;
    radio.begin(FlrcProfile{});
    radio.start_receive();

    constexpr std::array<std::uint8_t, 8> payload{{8, 7, 6, 5, 4, 3, 2, 1}};
    expect(radio.inject_received(payload.data(), payload.size(), -71),
           "valid packet injected");
    expect(radio.state() == RadioState::Standby, "pending RX packet leaves radio in standby");

    std::array<std::uint8_t, 7> small{};
    notoryx::flrc::RxMetadata metadata{};
    expect(radio.read_received(small.data(), small.size(), metadata) ==
               RadioResult::BufferTooSmall,
           "undersized output reports buffer-too-small");
    expect(radio.state() == RadioState::Standby,
           "undersized read preserves pending packet");

    std::array<std::uint8_t, 8> destination{};
    expect(radio.read_received(destination.data(), destination.size(), metadata) ==
               RadioResult::Ok,
           "packet can be read after buffer-too-small");
    expect(metadata.crc_valid, "delivered packet marked CRC-valid");
    expect(metadata.payload_length == payload.size(), "RX length reported");
    expect(metadata.rssi_dbm == -71, "RSSI metadata retained");
    expect(destination == payload, "RX payload copied intact");
}

void test_invalid_crc_is_not_delivered() {
    MockFlrcRadio radio;
    radio.begin(FlrcProfile{});
    radio.start_receive();
    constexpr std::array<std::uint8_t, 6> payload{{1, 2, 3, 4, 5, 6}};
    expect(!radio.inject_received(payload.data(), payload.size(), -90, false),
           "CRC-invalid packet is rejected");
    expect(radio.crc_failures() == 1, "CRC failure counted");
    std::array<std::uint8_t, 8> destination{};
    notoryx::flrc::RxMetadata metadata{};
    expect(radio.read_received(destination.data(), destination.size(), metadata) ==
               RadioResult::Busy,
           "CRC-invalid packet is not exposed to caller");
}

void test_invalid_profile_and_payload_rejected() {
    MockFlrcRadio radio;
    auto invalid = FlrcProfile{};
    invalid.frequency_mhz = 0.0;
    expect(radio.begin(invalid) == RadioResult::InvalidArgument,
           "invalid profile rejected");
    expect(radio.begin(FlrcProfile{}) == RadioResult::Ok,
           "valid profile can initialize after invalid attempt");
    std::array<std::uint8_t, 5> short_payload{};
    expect(radio.start_transmit(short_payload.data(), short_payload.size()) ==
               RadioResult::InvalidArgument,
           "payload below PHY bounds rejected");
}

}  // namespace

int main() {
    test_initialization_and_state_transitions();
    test_transmit_copies_input_and_completes_asynchronously();
    test_receive_preserves_packet_when_destination_is_too_small();
    test_invalid_crc_is_not_delivered();
    test_invalid_profile_and_payload_rejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All mock radio conformance tests passed\n";
    return EXIT_SUCCESS;
}

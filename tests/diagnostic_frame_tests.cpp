#include "notoryx_flrc/diagnostic_frame.hpp"

#include <array>
#include <cstdlib>
#include <cstdint>
#include <iostream>

using namespace notoryx::flrc::diagnostic;

namespace {
int failures = 0;

void expect(bool condition, const char* name) {
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}

void test_crc_reference_vector() {
    constexpr std::uint8_t text[] = {'1','2','3','4','5','6','7','8','9'};
    expect(crc16_ccitt_false(text, sizeof(text)) == 0x29B1U,
           "CRC-16/CCITT-FALSE known vector");
}

void test_round_trip() {
    constexpr std::array<std::uint8_t, 5> payload{{0x00, 0x7F, 0x80, 0xA5, 0xFF}};
    std::array<std::uint8_t, kMaxRadioPacketBytes> packet{};
    const auto encoded = encode_frame(0xBEEF, payload.data(), payload.size(),
                                      packet.data(), packet.size());
    expect(encoded.ok(), "encode valid frame");
    expect(encoded.bytes_written == kOverheadBytes + payload.size(),
           "encoded length includes header and checksum");

    FrameView view{};
    expect(decode_frame(packet.data(), encoded.bytes_written, view) ==
               FrameError::None,
           "decode encoded frame");
    expect(view.sequence == 0xBEEFU, "sequence round-trips");
    expect(view.payload_length == payload.size(), "payload length round-trips");
    bool payload_matches = view.payload_length == payload.size();
    for (std::size_t i = 0; i < payload.size() && payload_matches; ++i) {
        payload_matches = view.payload[i] == payload[i];
    }
    expect(payload_matches, "payload bytes round-trip");
}

void test_empty_and_maximum_payloads() {
    std::array<std::uint8_t, kMaxRadioPacketBytes> packet{};
    const auto empty = encode_frame(1, nullptr, 0, packet.data(), packet.size());
    expect(empty.ok() && empty.bytes_written == kOverheadBytes,
           "empty diagnostic payload is permitted");

    std::array<std::uint8_t, kMaxPayloadBytes> payload{};
    const auto maximum = encode_frame(2, payload.data(), payload.size(),
                                      packet.data(), packet.size());
    expect(maximum.ok() && maximum.bytes_written == kMaxRadioPacketBytes,
           "maximum payload fits one 127-byte radio packet");
}

void test_encode_rejects_bad_arguments() {
    std::array<std::uint8_t, kMaxRadioPacketBytes> packet{};
    std::array<std::uint8_t, kMaxPayloadBytes + 1> oversized{};
    expect(encode_frame(0, oversized.data(), oversized.size(),
                        packet.data(), packet.size()).error ==
               FrameError::PayloadTooLarge,
           "oversized payload rejected");
    expect(encode_frame(0, nullptr, 1, packet.data(), packet.size()).error ==
               FrameError::NullBuffer,
           "null payload with nonzero length rejected");
    expect(encode_frame(0, nullptr, 0, nullptr, 0).error ==
               FrameError::NullBuffer,
           "null output rejected");
    expect(encode_frame(0, packet.data(), 1, packet.data(), 1).error ==
               FrameError::BufferTooSmall,
           "short output buffer rejected");
}

void test_decode_rejects_malformed_packets() {
    std::array<std::uint8_t, kMaxRadioPacketBytes> packet{};
    FrameView view{};
    expect(decode_frame(nullptr, 0, view) == FrameError::NullBuffer,
           "null packet rejected");
    expect(decode_frame(packet.data(), kOverheadBytes - 1, view) ==
               FrameError::PacketTooShort,
           "short packet rejected");

    const auto encoded = encode_frame(7, nullptr, 0, packet.data(), packet.size());
    expect(encoded.ok(), "prepare malformed packet tests");

    packet[0] = 0;
    expect(decode_frame(packet.data(), encoded.bytes_written, view) ==
               FrameError::BadMagic,
           "bad magic rejected");

    encode_frame(7, nullptr, 0, packet.data(), packet.size());
    packet[2] = 99;
    expect(decode_frame(packet.data(), encoded.bytes_written, view) ==
               FrameError::UnsupportedVersion,
           "unsupported version rejected");

    encode_frame(7, nullptr, 0, packet.data(), packet.size());
    packet[3] = 1;
    expect(decode_frame(packet.data(), encoded.bytes_written, view) ==
               FrameError::UnsupportedFlags,
           "reserved flags rejected");

    encode_frame(7, nullptr, 0, packet.data(), packet.size());
    packet[6] = 1;
    expect(decode_frame(packet.data(), encoded.bytes_written, view) ==
               FrameError::LengthMismatch,
           "length mismatch rejected");

    encode_frame(7, nullptr, 0, packet.data(), packet.size());
    packet[kHeaderBytes] ^= 0x01U;
    expect(decode_frame(packet.data(), encoded.bytes_written, view) ==
               FrameError::ChecksumMismatch,
           "checksum corruption rejected");
}

}  // namespace

int main() {
    test_crc_reference_vector();
    test_round_trip();
    test_empty_and_maximum_payloads();
    test_encode_rejects_bad_arguments();
    test_decode_rejects_malformed_packets();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All diagnostic frame tests passed\n";
    return EXIT_SUCCESS;
}

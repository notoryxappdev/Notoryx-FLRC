#include "notoryx_flrc/diagnostic_frame.hpp"

namespace notoryx::flrc::diagnostic {
namespace {

constexpr std::uint8_t kMagic0 = 0x4E;  // N
constexpr std::uint8_t kMagic1 = 0x58;  // X
constexpr std::uint8_t kReservedFlags = 0x00;

std::uint16_t read_u16_le(const std::uint8_t* data) noexcept {
    return static_cast<std::uint16_t>(data[0]) |
           static_cast<std::uint16_t>(
               static_cast<std::uint16_t>(data[1]) << 8U);
}

void write_u16_le(std::uint8_t* destination, std::uint16_t value) noexcept {
    destination[0] = static_cast<std::uint8_t>(value & 0xFFU);
    destination[1] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
}

}  // namespace

std::uint16_t crc16_ccitt_false(const std::uint8_t* data,
                                std::size_t length) noexcept {
    if (data == nullptr && length != 0) {
        return 0;
    }

    std::uint16_t crc = 0xFFFFU;
    for (std::size_t index = 0; index < length; ++index) {
        crc ^= static_cast<std::uint16_t>(
            static_cast<std::uint16_t>(data[index]) << 8U);
        for (unsigned bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x8000U) != 0
                      ? static_cast<std::uint16_t>((crc << 1U) ^ 0x1021U)
                      : static_cast<std::uint16_t>(crc << 1U);
        }
    }
    return crc;
}

FrameResult encode_frame(std::uint16_t sequence,
                         const std::uint8_t* payload,
                         std::size_t payload_length,
                         std::uint8_t* destination,
                         std::size_t capacity) noexcept {
    if (destination == nullptr || (payload == nullptr && payload_length != 0)) {
        return {FrameError::NullBuffer, 0};
    }
    if (payload_length > kMaxPayloadBytes) {
        return {FrameError::PayloadTooLarge, 0};
    }

    const std::size_t total_length = kOverheadBytes + payload_length;
    if (capacity < total_length) {
        return {FrameError::BufferTooSmall, 0};
    }

    destination[0] = kMagic0;
    destination[1] = kMagic1;
    destination[2] = kProtocolVersion;
    destination[3] = kReservedFlags;
    write_u16_le(destination + 4, sequence);
    destination[6] = static_cast<std::uint8_t>(payload_length);

    for (std::size_t index = 0; index < payload_length; ++index) {
        destination[kHeaderBytes + index] = payload[index];
    }

    const auto checksum = crc16_ccitt_false(destination,
                                             kHeaderBytes + payload_length);
    write_u16_le(destination + kHeaderBytes + payload_length, checksum);
    return {FrameError::None, total_length};
}

FrameError decode_frame(const std::uint8_t* packet,
                        std::size_t packet_length,
                        FrameView& frame) noexcept {
    frame = {};
    if (packet == nullptr) {
        return FrameError::NullBuffer;
    }
    if (packet_length < kOverheadBytes) {
        return FrameError::PacketTooShort;
    }
    if (packet_length > kMaxRadioPacketBytes) {
        return FrameError::PacketTooLarge;
    }
    if (packet[0] != kMagic0 || packet[1] != kMagic1) {
        return FrameError::BadMagic;
    }
    if (packet[2] != kProtocolVersion) {
        return FrameError::UnsupportedVersion;
    }
    if (packet[3] != kReservedFlags) {
        return FrameError::UnsupportedFlags;
    }

    const std::size_t payload_length = packet[6];
    if (payload_length > kMaxPayloadBytes ||
        packet_length != kOverheadBytes + payload_length) {
        return FrameError::LengthMismatch;
    }

    const std::size_t checksum_offset = kHeaderBytes + payload_length;
    const auto expected = read_u16_le(packet + checksum_offset);
    const auto actual = crc16_ccitt_false(packet, checksum_offset);
    if (actual != expected) {
        return FrameError::ChecksumMismatch;
    }

    frame.sequence = read_u16_le(packet + 4);
    frame.payload = packet + kHeaderBytes;
    frame.payload_length = payload_length;
    return FrameError::None;
}

}  // namespace notoryx::flrc::diagnostic

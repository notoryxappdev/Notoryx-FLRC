#pragma once

#include <cstddef>
#include <cstdint>

namespace notoryx::flrc::diagnostic {

// This is a NOTORYX development/diagnostic envelope, not a MeshCore wire
// format. It is intentionally small and bounded for raw FLRC bench tests.
constexpr std::size_t kMaxRadioPacketBytes = 127;
constexpr std::size_t kHeaderBytes = 7;
constexpr std::size_t kCrcBytes = 2;
constexpr std::size_t kOverheadBytes = kHeaderBytes + kCrcBytes;
constexpr std::size_t kMaxPayloadBytes =
    kMaxRadioPacketBytes - kOverheadBytes;
constexpr std::uint8_t kProtocolVersion = 1;

enum class FrameError : std::uint8_t {
    None,
    NullBuffer,
    PayloadTooLarge,
    BufferTooSmall,
    PacketTooShort,
    PacketTooLarge,
    BadMagic,
    UnsupportedVersion,
    UnsupportedFlags,
    LengthMismatch,
    ChecksumMismatch,
};

struct FrameView {
    std::uint16_t sequence{0};
    const std::uint8_t* payload{nullptr};
    std::size_t payload_length{0};
};

struct FrameResult {
    FrameError error{FrameError::None};
    std::size_t bytes_written{0};

    constexpr bool ok() const noexcept {
        return error == FrameError::None;
    }
};

// Encodes [magic:2][version:1][flags:1][sequence:2][length:1]
// [payload:N][CRC16-CCITT-FALSE:2]. All multi-byte integers are little-endian.
// Reserved flags must be zero. CRC covers the header and payload.
FrameResult encode_frame(std::uint16_t sequence,
                         const std::uint8_t* payload,
                         std::size_t payload_length,
                         std::uint8_t* destination,
                         std::size_t capacity) noexcept;

// The returned payload view aliases the input packet. The caller must keep
// the packet buffer alive and unchanged while using the view.
FrameError decode_frame(const std::uint8_t* packet,
                        std::size_t packet_length,
                        FrameView& frame) noexcept;

std::uint16_t crc16_ccitt_false(const std::uint8_t* data,
                                std::size_t length) noexcept;

}  // namespace notoryx::flrc::diagnostic

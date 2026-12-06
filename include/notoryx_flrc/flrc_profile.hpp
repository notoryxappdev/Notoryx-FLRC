#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace notoryx::flrc {

// SX1280/SX1281 FLRC modulation rates documented by Semtech.
// These are PHY bit rates, not application throughput guarantees.
enum class BitRateKbps : std::uint16_t {
    Kbps260 = 260,
    Kbps325 = 325,
    Kbps520 = 520,
    Kbps650 = 650,
    Kbps1000 = 1000,
    Kbps1300 = 1300,
};

enum class CodingRate : std::uint8_t {
    Rate1_2,
    Rate3_4,
    Rate1_1,
};

enum class DataShaping : std::uint8_t {
    None,
    GaussianBt0_5,
    GaussianBt1_0,
};

struct FlrcProfile {
    // SX1280/SX1281 operating band. Regulatory channel and EIRP rules
    // are country- and installation-specific and must be checked separately.
    double frequency_mhz{2400.0};
    BitRateKbps bit_rate{BitRateKbps::Kbps650};
    CodingRate coding_rate{CodingRate::Rate3_4};
    DataShaping data_shaping{DataShaping::GaussianBt0_5};
    std::uint16_t preamble_length{16};
    std::array<std::uint8_t, 4> sync_word{{0x12, 0xAD, 0xA5, 0xA5}};
    std::uint8_t crc_bytes{2};
    std::uint8_t max_payload_bytes{127};
};

enum class ProfileError : std::uint8_t {
    None,
    FrequencyOutOfRange,
    UnsupportedBitRate,
    InvalidCodingRate,
    InvalidDataShaping,
    InvalidPreambleLength,
    InvalidCrcLength,
    PayloadLimitOutOfRange,
};

struct ProfileValidation {
    ProfileError error{ProfileError::None};

    constexpr bool ok() const noexcept {
        return error == ProfileError::None;
    }

    constexpr explicit operator bool() const noexcept {
        return ok();
    }
};

// Validates hardware-level FLRC parameters only. This function does not
// certify that a frequency, output power, antenna, or installation is legal
// in any particular jurisdiction.
ProfileValidation validate_profile(const FlrcProfile& profile) noexcept;

constexpr bool is_valid_payload_length(std::size_t length,
                                       std::size_t configured_limit = 127) noexcept {
    return length >= 6 && length <= 127 && length <= configured_limit;
}

}  // namespace notoryx::flrc

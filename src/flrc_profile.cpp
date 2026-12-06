#include "notoryx_flrc/flrc_profile.hpp"

#include <cmath>

namespace notoryx::flrc {
namespace {

bool is_supported_bit_rate(BitRateKbps rate) noexcept {
    switch (rate) {
        case BitRateKbps::Kbps260:
        case BitRateKbps::Kbps325:
        case BitRateKbps::Kbps520:
        case BitRateKbps::Kbps650:
        case BitRateKbps::Kbps1000:
        case BitRateKbps::Kbps1300:
            return true;
    }
    return false;
}

bool is_valid_coding_rate(CodingRate rate) noexcept {
    switch (rate) {
        case CodingRate::Rate1_2:
        case CodingRate::Rate3_4:
        case CodingRate::Rate1_1:
            return true;
    }
    return false;
}

bool is_valid_data_shaping(DataShaping shaping) noexcept {
    switch (shaping) {
        case DataShaping::None:
        case DataShaping::GaussianBt0_5:
        case DataShaping::GaussianBt1_0:
            return true;
    }
    return false;
}

}  // namespace

ProfileValidation validate_profile(const FlrcProfile& profile) noexcept {
    if (!std::isfinite(profile.frequency_mhz) ||
        profile.frequency_mhz < 2400.0 ||
        profile.frequency_mhz > 2500.0) {
        return {ProfileError::FrequencyOutOfRange};
    }

    if (!is_supported_bit_rate(profile.bit_rate)) {
        return {ProfileError::UnsupportedBitRate};
    }

    if (!is_valid_coding_rate(profile.coding_rate)) {
        return {ProfileError::InvalidCodingRate};
    }

    if (!is_valid_data_shaping(profile.data_shaping)) {
        return {ProfileError::InvalidDataShaping};
    }

    if (profile.preamble_length == 0) {
        return {ProfileError::InvalidPreambleLength};
    }

    if (profile.crc_bytes < 2 || profile.crc_bytes > 4) {
        return {ProfileError::InvalidCrcLength};
    }

    if (profile.max_payload_bytes < 6 || profile.max_payload_bytes > 127) {
        return {ProfileError::PayloadLimitOutOfRange};
    }

    return {ProfileError::None};
}

}  // namespace notoryx::flrc

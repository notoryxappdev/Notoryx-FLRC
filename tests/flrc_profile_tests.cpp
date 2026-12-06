#include "notoryx_flrc/flrc_profile.hpp"
#include "notoryx_flrc/flrc_radio.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <type_traits>

using notoryx::flrc::BitRateKbps;
using notoryx::flrc::CodingRate;
using notoryx::flrc::DataShaping;
using notoryx::flrc::FlrcProfile;
using notoryx::flrc::ProfileError;
using notoryx::flrc::validate_profile;

namespace {

int failures = 0;

void expect(bool condition, const char* name) {
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}

void test_default_profile_is_valid() {
    const FlrcProfile profile{};
    expect(validate_profile(profile).ok(), "default profile validates");
}

void test_supported_bit_rates() {
    constexpr BitRateKbps rates[] = {
        BitRateKbps::Kbps260, BitRateKbps::Kbps325,
        BitRateKbps::Kbps520, BitRateKbps::Kbps650,
        BitRateKbps::Kbps1000, BitRateKbps::Kbps1300,
    };
    for (const auto rate : rates) {
        FlrcProfile profile{};
        profile.bit_rate = rate;
        expect(validate_profile(profile).ok(), "documented bit rate accepted");
    }

    FlrcProfile invalid{};
    invalid.bit_rate = static_cast<BitRateKbps>(777);
    expect(validate_profile(invalid).error == ProfileError::UnsupportedBitRate,
           "unsupported bit rate rejected");
}

void test_frequency_validation() {
    FlrcProfile profile{};
    profile.frequency_mhz = 2400.0;
    expect(validate_profile(profile).ok(), "lower frequency boundary accepted");
    profile.frequency_mhz = 2500.0;
    expect(validate_profile(profile).ok(), "upper frequency boundary accepted");
    profile.frequency_mhz = 2399.999;
    expect(validate_profile(profile).error == ProfileError::FrequencyOutOfRange,
           "frequency below band rejected");
    profile.frequency_mhz = 2500.001;
    expect(validate_profile(profile).error == ProfileError::FrequencyOutOfRange,
           "frequency above band rejected");
    profile.frequency_mhz = std::numeric_limits<double>::quiet_NaN();
    expect(validate_profile(profile).error == ProfileError::FrequencyOutOfRange,
           "NaN frequency rejected");
    profile.frequency_mhz = std::numeric_limits<double>::infinity();
    expect(validate_profile(profile).error == ProfileError::FrequencyOutOfRange,
           "infinite frequency rejected");
}

void test_coding_and_shaping_enums() {
    FlrcProfile profile{};
    profile.coding_rate = CodingRate::Rate1_2;
    expect(validate_profile(profile).ok(), "1/2 coding rate accepted");
    profile.coding_rate = CodingRate::Rate1_1;
    expect(validate_profile(profile).ok(), "1/1 coding rate accepted");
    profile.coding_rate = static_cast<CodingRate>(99);
    expect(validate_profile(profile).error == ProfileError::InvalidCodingRate,
           "invalid coding rate rejected");

    profile = FlrcProfile{};
    profile.data_shaping = DataShaping::None;
    expect(validate_profile(profile).ok(), "no shaping accepted");
    profile.data_shaping = DataShaping::GaussianBt1_0;
    expect(validate_profile(profile).ok(), "BT 1.0 accepted");
    profile.data_shaping = static_cast<DataShaping>(99);
    expect(validate_profile(profile).error == ProfileError::InvalidDataShaping,
           "invalid shaping rejected");
}

void test_preamble_crc_and_payload_limits() {
    FlrcProfile profile{};
    profile.preamble_length = 0;
    expect(validate_profile(profile).error == ProfileError::InvalidPreambleLength,
           "zero preamble rejected");

    profile = FlrcProfile{};
    profile.crc_bytes = 1;
    expect(validate_profile(profile).error == ProfileError::InvalidCrcLength,
           "one-byte CRC rejected");
    profile.crc_bytes = 4;
    expect(validate_profile(profile).ok(), "four-byte CRC accepted");
    profile.crc_bytes = 5;
    expect(validate_profile(profile).error == ProfileError::InvalidCrcLength,
           "five-byte CRC rejected");

    profile = FlrcProfile{};
    profile.max_payload_bytes = 5;
    expect(validate_profile(profile).error == ProfileError::PayloadLimitOutOfRange,
           "payload limit below hardware minimum rejected");
    profile.max_payload_bytes = 128;
    expect(validate_profile(profile).error == ProfileError::PayloadLimitOutOfRange,
           "payload limit above hardware maximum rejected");
}

void test_payload_length_bounds() {
    using notoryx::flrc::is_valid_payload_length;
    expect(!is_valid_payload_length(0), "empty payload rejected");
    expect(!is_valid_payload_length(5), "payload below minimum rejected");
    expect(is_valid_payload_length(6), "minimum payload accepted");
    expect(is_valid_payload_length(127), "maximum payload accepted");
    expect(!is_valid_payload_length(128), "payload above maximum rejected");
    expect(!is_valid_payload_length(64, 32), "configured payload limit enforced");
    expect(is_valid_payload_length(32, 32), "configured payload limit boundary accepted");
}

void test_radio_contract_is_abstract() {
    static_assert(std::is_abstract<notoryx::flrc::IFlrcRadio>::value,
                  "hardware contract must require a concrete driver");
    expect(true, "radio contract remains abstract");
}

}  // namespace

int main() {
    test_default_profile_is_valid();
    test_supported_bit_rates();
    test_frequency_validation();
    test_coding_and_shaping_enums();
    test_preamble_crc_and_payload_limits();
    test_payload_length_bounds();
    test_radio_contract_is_abstract();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return EXIT_FAILURE;
    }

    std::cout << "All FLRC profile tests passed\n";
    return EXIT_SUCCESS;
}

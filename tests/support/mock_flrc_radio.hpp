#pragma once

#include "notoryx_flrc/flrc_radio.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace notoryx::flrc::test {

class MockFlrcRadio final : public IFlrcRadio {
public:
    RadioResult begin(const FlrcProfile& profile) noexcept override {
        if (!validate_profile(profile)) {
            return RadioResult::InvalidArgument;
        }
        profile_ = profile;
        initialized_ = true;
        state_ = RadioState::Standby;
        return RadioResult::Ok;
    }

    RadioResult start_receive() noexcept override {
        if (!initialized_) {
            return RadioResult::NotInitialized;
        }
        if (state_ == RadioState::Transmitting || rx_pending_) {
            return RadioResult::Busy;
        }
        state_ = RadioState::Receiving;
        return RadioResult::Ok;
    }

    RadioResult start_transmit(const std::uint8_t* payload,
                               std::size_t length) noexcept override {
        if (!initialized_) {
            return RadioResult::NotInitialized;
        }
        if (payload == nullptr) {
            return RadioResult::InvalidArgument;
        }
        if (!is_valid_payload_length(length, profile_.max_payload_bytes)) {
            return RadioResult::InvalidArgument;
        }
        if (state_ == RadioState::Transmitting || rx_pending_ ||
            state_ == RadioState::Sleeping || state_ == RadioState::Fault) {
            return RadioResult::Busy;
        }

        for (std::size_t i = 0; i < length; ++i) {
            tx_buffer_[i] = payload[i];
        }
        tx_length_ = length;
        state_ = RadioState::Transmitting;
        return RadioResult::Ok;
    }

    RadioResult read_received(std::uint8_t* destination,
                              std::size_t capacity,
                              RxMetadata& metadata) noexcept override {
        if (!initialized_) {
            return RadioResult::NotInitialized;
        }
        if (!rx_pending_) {
            return RadioResult::Busy;
        }
        if (destination == nullptr) {
            return RadioResult::InvalidArgument;
        }
        if (capacity < rx_metadata_.payload_length) {
            return RadioResult::BufferTooSmall;
        }

        for (std::size_t i = 0; i < rx_metadata_.payload_length; ++i) {
            destination[i] = rx_buffer_[i];
        }
        metadata = rx_metadata_;
        rx_pending_ = false;
        state_ = RadioState::Standby;
        return RadioResult::Ok;
    }

    RadioResult standby() noexcept override {
        if (!initialized_) {
            return RadioResult::NotInitialized;
        }
        if (state_ == RadioState::Transmitting) {
            return RadioResult::Busy;
        }
        state_ = RadioState::Standby;
        return RadioResult::Ok;
    }

    RadioResult sleep() noexcept override {
        if (!initialized_) {
            return RadioResult::NotInitialized;
        }
        if (state_ == RadioState::Transmitting || rx_pending_) {
            return RadioResult::Busy;
        }
        state_ = RadioState::Sleeping;
        return RadioResult::Ok;
    }

    RadioState state() const noexcept override {
        return state_;
    }

    // Test controls simulate asynchronous hardware events. They are not part
    // of the production radio interface.
    bool complete_transmit() noexcept {
        if (state_ != RadioState::Transmitting) {
            return false;
        }
        state_ = RadioState::Standby;
        return true;
    }

    bool inject_received(const std::uint8_t* payload,
                         std::size_t length,
                         std::int16_t rssi_dbm,
                         bool crc_valid = true) noexcept {
        if (state_ != RadioState::Receiving || rx_pending_ ||
            payload == nullptr ||
            !is_valid_payload_length(length, profile_.max_payload_bytes)) {
            return false;
        }
        if (!crc_valid) {
            ++crc_failures_;
            return false;
        }

        for (std::size_t i = 0; i < length; ++i) {
            rx_buffer_[i] = payload[i];
        }
        rx_metadata_ = {rssi_dbm, true, length};
        rx_pending_ = true;
        state_ = RadioState::Standby;
        return true;
    }

    std::size_t last_transmit_length() const noexcept {
        return tx_length_;
    }

    const std::uint8_t* last_transmitted_payload() const noexcept {
        return tx_buffer_.data();
    }

    std::uint32_t crc_failures() const noexcept {
        return crc_failures_;
    }

private:
    FlrcProfile profile_{};
    std::array<std::uint8_t, 127> tx_buffer_{};
    std::array<std::uint8_t, 127> rx_buffer_{};
    std::size_t tx_length_{0};
    RxMetadata rx_metadata_{};
    RadioState state_{RadioState::Uninitialized};
    std::uint32_t crc_failures_{0};
    bool initialized_{false};
    bool rx_pending_{false};
};

}  // namespace notoryx::flrc::test

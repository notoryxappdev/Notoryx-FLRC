#pragma once

#include "notoryx_flrc/flrc_profile.hpp"

#include <cstddef>
#include <cstdint>

namespace notoryx::flrc {

enum class RadioResult : std::uint8_t {
    Ok,
    NotInitialized,
    InvalidArgument,
    Busy,
    BufferTooSmall,
    IoError,
    Timeout,
};

enum class RadioState : std::uint8_t {
    Uninitialized,
    Standby,
    Receiving,
    Transmitting,
    Sleeping,
    Fault,
};

struct RxMetadata {
    std::int16_t rssi_dbm{0};
    bool crc_valid{false};
    std::size_t payload_length{0};
};

// Hardware adapter contract for an SX1280/SX1281 FLRC implementation.
//
// Implementations must be non-blocking for start_receive/start_transmit.
// start_transmit must copy the supplied payload before returning Ok; callers
// may reuse their input buffer immediately. read_received must never truncate
// a packet: return BufferTooSmall and preserve the pending packet if capacity
// is insufficient. A packet with invalid CRC must not be delivered as valid.
//
// This is an interface only. No concrete SPI/GPIO driver is included until an
// exact target board, pin map, and radio front-end are selected.
class IFlrcRadio {
public:
    virtual ~IFlrcRadio() = default;

    virtual RadioResult begin(const FlrcProfile& profile) noexcept = 0;
    virtual RadioResult start_receive() noexcept = 0;
    virtual RadioResult start_transmit(const std::uint8_t* payload,
                                       std::size_t length) noexcept = 0;
    virtual RadioResult read_received(std::uint8_t* destination,
                                     std::size_t capacity,
                                     RxMetadata& metadata) noexcept = 0;
    virtual RadioResult standby() noexcept = 0;
    virtual RadioResult sleep() noexcept = 0;
    virtual RadioState state() const noexcept = 0;
};

}  // namespace notoryx::flrc

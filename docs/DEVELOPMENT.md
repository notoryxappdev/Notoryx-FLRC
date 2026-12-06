# Host Development

The initial NOTORYX FLRC core is a portable C++17 library. It can be compiled and tested without a radio board. This validates profile rules and the hardware-adapter contract; it does not validate RF operation.

## Requirements

- CMake 3.16 or newer
- A C++17 compiler (GCC, Clang, or MSVC)
- CTest (included with CMake)

## Configure, build, and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DNOTORYX_FLRC_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Current implementation boundary

Implemented:
- FLRC profile data types and validation.
- Supported SX128x FLRC raw bit-rate enumeration.
- Basic hardware-parameter bounds for frequency, CRC length, preamble, and payload size.
- Abstract non-blocking radio driver contract.
- Host-side unit tests and GitHub Actions CI.

Not implemented:
- SPI/GPIO driver for any physical board.
- RadioLib adapter or SX128x initialization.
- MeshCore packet transport or routing changes.
- RF channel/power regulatory policy.
- Gateway, node, or repeater firmware.

The profile validator's 2400–2500 MHz check is a hardware-band sanity check only. It is not permission to transmit on every frequency in that range. Before enabling RF, a target-specific regulatory policy must validate the selected channel, EIRP, antenna, and installation jurisdiction.

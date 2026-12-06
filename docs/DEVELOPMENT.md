# Development

NOTORYX FLRC currently has two development paths:

- A portable C++17 host library and CTest suite.
- An experimental PlatformIO firmware bring-up target for the LILYGO T3-S3 SX1280 variant.

## Host requirements

- CMake 3.16 or newer
- A C++17 compiler (GCC, Clang, or MSVC)
- CTest (included with CMake)

## Host configure, build, and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DNOTORYX_FLRC_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## T3-S3 SX1280 firmware build

Requirements: Python 3 and PlatformIO Core.

```sh
python -m pip install --upgrade platformio
pio run -e t3_s3_sx1280
pio device monitor -b 115200
```

See [LILYGO T3-S3 SX1280 bring-up](boards/LILYGO_T3_S3_SX1280.md) for the exact target pin map, serial commands, and bench procedure.

**Do not flash this target to an SX1262, SX127x, LR1110, or generic ESP32-S3 board.** It is specifically configured for the LILYGO T3-S3 hardware variant populated with an SX1280.

## Current implementation boundary

Implemented:
- FLRC profile data types and validation.
- Supported SX128x FLRC raw bit-rate enumeration.
- Basic hardware-parameter bounds for frequency, CRC length, preamble, and payload size.
- Abstract non-blocking radio driver contract.
- Host-side unit tests and GitHub Actions CI.
- Experimental SX1280 bring-up sketch using RadioLib.
- PlatformIO build environment and firmware compile workflow.

Not implemented or verified:
- A production-quality implementation of the common `IFlrcRadio` interface.
- Physical board bring-up, RF packet exchange, or hardware-in-the-loop tests.
- MeshCore packet transport or routing changes.
- Regulatory certification or a regional channel/power policy.
- Gateway, node, or repeater firmware.

The profile validator's 2400–2500 MHz check is a hardware-band sanity check only. It is not permission to transmit on every frequency in that range. Before enabling RF, validate the selected channel, EIRP, antenna, and installation jurisdiction.

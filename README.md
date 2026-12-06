# NOTORYX FLRC

**Status: Early implementation — host-side core in development; no board firmware released.**

NOTORYX FLRC is an independent mesh-radio development project exploring the SX1280/SX1281 2.4 GHz FLRC physical layer alongside conventional LoRa operation. The goal is to develop interoperable, testable radio transport capabilities for MeshCore-style networks without misrepresenting existing LoRa-only hardware as FLRC-capable.

This repository is the **development/source repository**. Versioned firmware binaries, checksums, release notes, and published artifacts belong in the separate [Notoryx-FLRC-Releases](https://github.com/SubpoenaMyCommits/Notoryx-FLRC-Releases) repository.

> Experimental project. The host-side core and tests are being built. No board-specific radio driver, firmware image, supported device, gateway, or MeshCore compatibility claim is currently released or verified.

## Project goals

- Evaluate SX1280/SX1281 FLRC operation as a distinct 2.4 GHz radio transport.
- Preserve MeshCore packet, identity, routing, and security semantics wherever technically compatible.
- Develop native FLRC node/repeater roles only for verified FLRC-capable boards.
- Investigate a dual-radio LoRa ↔ FLRC gateway with explicit packet-boundary, deduplication, loop-prevention, and failure-handling rules.
- Measure throughput, airtime, packet delivery, range, interference behavior, power consumption, and recovery.
- Keep the conventional LoRa path available; FLRC must not silently replace or break it.

## Implemented host-side foundation

- Portable C++17 core library with CMake.
- SX128x FLRC profile data types and parameter validation.
- Supported raw FLRC bit-rate enumeration (260, 325, 520, 650, 1000, and 1300 kbps).
- Abstract non-blocking radio-driver contract.
- Bounded diagnostic frame codec for bench testing (not MeshCore wire-compatible).
- Fixed-capacity FIFO queue with explicit full/empty behavior for event-loop packet handoff.
- Host-only mock radio for testing asynchronous adapter contract behavior.
- Host-side unit tests for profile and payload-boundary validation.
- GitHub Actions workflow to build and run CTest.

These components do not access a radio and do not produce flashable firmware. See [host development instructions](docs/DEVELOPMENT.md) the [diagnostic frame format](docs/DIAGNOSTIC_FRAME_FORMAT.md), [bounded queue contract](docs/BOUNDED_QUEUE.md), and [mock radio testing](docs/MOCK_RADIO_TESTING.md).

## Important hardware distinction

A board's processor or product family does not establish its radio capability. Many existing MeshCore boards use sub-GHz SX1262 or LR1110 radios. Those radios do not become SX1280/SX1281 FLRC radios through firmware changes.

Every target must be verified against its exact board revision, radio IC, RF front end, antenna, pin map, and regional regulatory requirements before it is marked supported.

See [hardware compatibility](docs/HARDWARE_COMPATIBILITY.md).

## Repository status

| Area | Status |
|---|---|
| Product scope and boundaries | Documented |
| Portable C++17 core | Implemented; CI validation pending |
| FLRC profile validation | Implemented; CI validation pending |
| Radio adapter contract | Defined; no concrete driver |
| Hardware verification | In progress |
| SX128x SPI/GPIO driver | Not started |
| MeshCore integration | Not started |
| LoRa ↔ FLRC gateway | Not started |
| Host CI | Configured; results pending |
| Hardware-in-the-loop tests | Not started |
| Firmware/release artifacts | None |

See the [development roadmap](docs/ROADMAP.md), [architecture notes](docs/ARCHITECTURE.md), and [hardware compatibility](docs/HARDWARE_COMPATIBILITY.md).

## Development environment

Requirements: CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DNOTORYX_FLRC_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Do not attempt to flash this repository; the current build is a host library and test executable, not radio firmware.

## Development principles

1. Verify hardware before enabling a board build target.
2. Keep radio modulation, packet framing, and mesh routing as separate concerns.
3. Do not change MeshCore wire formats or cryptographic behavior without compatibility tests and explicit documentation.
4. Never claim interoperability based only on a successful compile.
5. Require hardware-in-the-loop testing before calling a radio target supported.
6. Never commit credentials, private keys, device secrets, or production network configuration.
7. Do not treat a hardware-band frequency check as regulatory authorization to transmit.

## License

License selection is pending review of the upstream code and dependencies that may be incorporated. No upstream source has been copied into this repository at this stage.

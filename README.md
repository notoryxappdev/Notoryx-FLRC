# NOTORYX FLRC

**Status: Project bootstrap — no firmware implementation yet**

NOTORYX FLRC is an independent mesh-radio development project exploring a high-speed 2.4 GHz FLRC physical layer alongside conventional LoRa operation. The goal is to develop interoperable, testable radio transport capabilities for MeshCore-style networks without misrepresenting existing LoRa-only hardware as FLRC-capable.

This repository is the **development/source repository**. Versioned firmware binaries, checksums, release notes, and published artifacts belong in the separate [Notoryx-FLRC-Releases](https://github.com/SubpoenaMyCommits/Notoryx-FLRC-Releases) repository.

> Experimental project. No firmware image, supported device, gateway, or MeshCore compatibility claim is currently released or verified.

## Project goals

- Evaluate SX1280/SX1281 FLRC operation as a distinct 2.4 GHz radio transport.
- Preserve MeshCore packet, identity, routing, and security semantics wherever technically compatible.
- Develop native FLRC node/repeater roles only for verified FLRC-capable boards.
- Investigate a dual-radio LoRa ↔ FLRC gateway with explicit packet-boundary, deduplication, loop-prevention, and failure-handling rules.
- Measure throughput, airtime, packet delivery, range, interference behavior, power consumption, and recovery.
- Keep the conventional LoRa path available; FLRC must not silently replace or break it.

## Important hardware distinction

A board's processor or product family does not establish its radio capability. Many existing MeshCore boards use sub-GHz SX1262 or LR1110 radios. Those radios do not become SX1280/SX1281 FLRC radios through firmware changes.

Every target must be verified against its exact board revision, radio IC, RF front end, antenna, pin map, and regional regulatory requirements before it is marked supported.

See [hardware compatibility](docs/HARDWARE_COMPATIBILITY.md).

## Repository status

| Area | Status |
|---|---|
| Product scope and boundaries | Documented |
| Hardware verification | In progress |
| FLRC radio driver | Not started |
| MeshCore integration | Not started |
| LoRa ↔ FLRC gateway | Not started |
| Automated tests and CI | Not started |
| Firmware builds | Not configured |
| Release artifacts | None |

See the [development roadmap](docs/ROADMAP.md) and [architecture notes](docs/ARCHITECTURE.md).

## Development environment

The repository does not yet contain firmware source or a build configuration. Build instructions will be added after the initial target board and implementation baseline are selected. Do not attempt to flash this repository; it does not currently produce firmware.

## Development principles

1. Verify hardware before enabling a build target.
2. Keep radio modulation, packet framing, and mesh routing as separate concerns.
3. Do not change MeshCore wire formats or cryptographic behavior without compatibility tests and explicit documentation.
4. Never claim interoperability based only on a successful compile.
5. Require hardware-in-the-loop testing before calling a radio target supported.
6. Never commit credentials, private keys, device secrets, or production network configuration.

## License

License selection is pending review of the upstream code and dependencies that may be incorporated. No upstream source has been copied into this repository at bootstrap.

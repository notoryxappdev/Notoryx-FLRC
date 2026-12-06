# NOTORYX FLRC Development Roadmap

This roadmap is a work plan, not a claim that features exist. Status is based on the repository audit performed during bootstrap.

## Phase 0 — Project definition and repository foundation

- [x] Confirm repository identity and source/release repository separation.
- [x] Record product goals and boundaries.
- [x] Record initial hardware candidates without claiming support.
- [x] Create a development branch for bootstrap work.
- [ ] Confirm exact first-generation FLRC board and radio module.
- [ ] Confirm upstream MeshCore revision and licensing/integration strategy.

## Phase 1 — Hardware and protocol feasibility

- [ ] Identify the exact FLRC radio IC (SX1280 or SX1281) on the selected board.
- [ ] Obtain board schematic, pin map, RF front-end details, antenna requirements, and power limits.
- [ ] Confirm SPI, BUSY, DIO/IRQ, RESET, RF switch, TCXO, and power-enable wiring.
- [ ] Confirm intended 2.4 GHz channel plan and applicable regional rules.
- [ ] Define a conservative initial FLRC profile and packet-length limits from the radio datasheet.
- [ ] Build a standalone radio bring-up test: reset, configure, TX, RX, CRC/FEC status, RSSI, and timeout recovery.
- [ ] Capture repeatable bench results before mesh integration.

**Exit gate:** At least two verified target devices exchange raw FLRC packets reliably under controlled bench conditions.

## Phase 2 — Radio transport implementation

- [x] Define a hardware-independent, non-blocking FLRC radio adapter contract.
- [x] Add FLRC profile validation for supported data rates, coding rates, shaping, frequency sanity, CRC, preamble, and payload limits.
- [x] Add host-side tests and automated CMake/CTest workflow.
- [ ] Add a concrete SX1280/SX1281 driver after selecting and verifying a board.
- [ ] Add a dedicated FLRC radio adapter implementation; do not overload LoRa-specific assumptions.
- [ ] Implement hardware initialization, state transitions, asynchronous TX/RX, IRQ handling, CRC/FEC reporting, and bounded timeouts.
- [ ] Implement radio-profile validation and safe defaults.
- [ ] Add packet-size, queue/backpressure, and airtime accounting.
- [ ] Add unit tests using a mock radio interface.
- [ ] Add hardware test procedures and captured test logs.

**Exit gate:** Automated tests pass and hardware-in-the-loop tests demonstrate stable bidirectional transport.

## Phase 3 — Mesh integration

- [ ] Map the upstream MeshCore radio abstraction and packet lifecycle.
- [ ] Confirm which protocol semantics can remain unchanged across a different PHY.
- [ ] Implement a FLRC-specific transport adapter behind a stable interface.
- [ ] Preserve identity, encryption, routing, deduplication, and packet validation behavior where compatible.
- [ ] Add interoperability tests against unmodified MeshCore LoRa nodes only where a defined gateway or shared transport permits it.
- [ ] Document incompatible features and wire-format boundaries.

**Exit gate:** Packet-level compatibility is demonstrated with reproducible tests; no compatibility claim is based solely on a successful build.

## Phase 4 — Node and repeater roles

- [ ] Add native FLRC node firmware for verified hardware.
- [ ] Add FLRC repeater forwarding with duplicate suppression and bounded queues.
- [ ] Add loop prevention, hop/TTL handling, congestion behavior, and restart recovery.
- [ ] Add diagnostics for packet counters, CRC/FEC failures, RSSI, queue depth, and uptime.
- [ ] Test simultaneous traffic, duplicate bursts, malformed frames, and power cycling.

**Exit gate:** Repeaters remain stable under sustained and adversarial test traffic without unbounded queue growth or forwarding loops.

## Phase 5 — Dual-radio LoRa ↔ FLRC gateway

- [ ] Select a board with two physically independent compatible radios or a verified external radio arrangement.
- [ ] Define explicit ingress/egress rules and packet translation boundaries.
- [ ] Preserve end-to-end encryption; do not decrypt/re-encrypt or alter identities without a documented protocol requirement.
- [ ] Implement cross-radio deduplication and loop prevention.
- [ ] Handle radio-specific MTU, airtime, retries, and congestion separately.
- [ ] Test link loss, one-radio failure, restart, duplicate traffic, and asymmetric reachability.

**Exit gate:** A documented gateway test matrix passes on physical hardware. A single-radio board is not described as a simultaneous dual-radio gateway.

## Phase 6 — Reliability, security, and performance

- [ ] Measure packet delivery ratio across distance and interference conditions.
- [ ] Measure effective throughput and airtime, not just configured PHY bit rate.
- [ ] Measure current draw in idle, RX, TX, and recovery states.
- [ ] Test Wi-Fi/Bluetooth coexistence where applicable.
- [ ] Fuzz frame parsing and test invalid lengths, CRC failures, queue exhaustion, and malformed input.
- [ ] Review key handling, debug output, OTA/update paths, and configuration storage.
- [ ] Run static analysis, formatting, dependency, and security checks.

## Phase 7 — Release preparation

- [ ] Pin source revisions and dependencies.
- [ ] Build reproducible firmware for each verified board/role.
- [ ] Run CI builds and automated tests.
- [ ] Complete hardware-in-the-loop acceptance tests.
- [ ] Produce firmware hashes/checksums and board-specific flashing instructions.
- [ ] Publish binaries, checksums, release notes, and known limitations to the separate releases repository.
- [ ] Tag the source repository only after the release gates pass.

## Current blockers

1. A host-side core now exists, but no board firmware or concrete radio driver exists yet.
2. No exact SX1280/SX1281 target board and verified pinout have been selected.
3. Upstream MeshCore currently excludes SX128X from its RadioLib build configuration; a direct build target cannot be assumed.
4. The named candidate boards include existing LoRa designs; their exact radio hardware must be verified individually.
5. No test equipment results or physical FLRC hardware validation are available in this repository.
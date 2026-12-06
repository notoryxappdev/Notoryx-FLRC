# Mock Radio and Adapter Conformance Tests

The host test suite includes a deterministic `MockFlrcRadio` implementation of `IFlrcRadio`. It is a test-support component only; it is not linked into firmware and does not emulate RF propagation, SX128x timing, interrupts, or the RadioLib implementation.

## Contract behaviors covered

- Initialization rejects an invalid FLRC profile.
- Operations before initialization report `NotInitialized`.
- Receive, standby, sleep, and transmit state transitions are deterministic.
- Transmit copies the caller's payload before returning, allowing the caller to reuse its input buffer.
- A second transmit while transmitting is rejected as busy.
- Simulated TX completion is asynchronous and explicit in the test.
- A receive buffer that is too small does not consume or truncate the pending packet.
- CRC-invalid packets are counted and never exposed as valid received payloads.
- RSSI, payload length, and CRC metadata are preserved for valid packets.

## Extending the tests for a hardware adapter

A concrete SX1280/SX1281 adapter should be tested against the same behavioral requirements, with hardware-in-the-loop tests added for actual IRQ timing, SPI failures, reset recovery, timeout behavior, and CRC/FEC status. The mock cannot establish any of those physical properties.

The mock is intentionally placed under `tests/support` so firmware targets cannot accidentally depend on it.

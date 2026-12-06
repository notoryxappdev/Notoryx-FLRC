# Proposed Architecture

**Status: Design proposal — not implemented.**

## System layers

The implementation should keep the radio PHY separate from mesh packet and routing behavior.

```text
Mesh roles and routing
        |
Mesh packet validation / deduplication
        |
Transport selection and gateway policy
        |
+----------------------+----------------------+
| LoRa radio adapter   | FLRC radio adapter   |
| existing PHY         | SX1280/SX1281 PHY    |
+----------------------+----------------------+
        |                         |
   LoRa transceiver          FLRC transceiver
```

The diagram describes intended separation, not an existing codebase.

## Design boundaries

### Radio adapter

Each radio adapter owns its hardware-specific behavior:

- Radio initialization and reset.
- Modulation and channel configuration.
- TX/RX state machine and interrupts.
- Packet buffer access and length validation.
- CRC/FEC result reporting.
- RSSI and other available link metrics.
- Airtime estimates and timeout handling.
- Recovery after failed TX/RX operations.

Do not assume LoRa spreading-factor, coding-rate, CAD, preamble, or airtime calculations apply to FLRC. Implement FLRC-specific calculations from the SX128x datasheet and verify them against measured radio behavior.

### Mesh packet layer

The mesh layer should remain independent of the physical modulation where possible. Packet identity, cryptographic integrity, routing semantics, hop limits, and deduplication must be preserved unless a documented incompatibility requires a deliberate boundary.

Do not invent a new packet header or silently modify upstream MeshCore packets.

### Gateway

A LoRa ↔ FLRC gateway must define which packet classes can cross the boundary, how duplicates are identified, and how loops are prevented. End-to-end encryption should remain intact. The gateway must not be assumed to translate incompatible radio frames automatically.

A true dual-radio gateway requires two compatible radio paths available at the same time. Time-multiplexing one transceiver is a different design and must be described and tested as such.

## Upstream integration finding

The inspected upstream MeshCore `platformio.ini` uses RadioLib 7.8.1 and explicitly defines `RADIOLIB_EXCLUDE_SX128X=1` in its common build flags. The inspected upstream radio wrappers are designed around the existing LoRa radio abstraction and LoRa-oriented parameters.

This means NOTORYX FLRC needs a deliberate integration design. Simply adding a board environment or changing a radio class macro is not sufficient. The FLRC path must be audited for modulation-specific assumptions throughout packet timing, channel activity detection, preamble handling, CRC status, and metrics.

Upstream reference: https://github.com/meshcore-dev/MeshCore

## Initial PHY profiles

The Semtech SX1280/SX1281 datasheet defines FLRC data-rate options including 260, 325, 520, 650, 1000, and 1300 kbps. These are PHY options, not expected application throughput. The initial profile must be selected only after validating bandwidth, coding rate, BT, sync word, CRC settings, packet length, RF front end, and regional constraints.

Reference: https://media.digikey.com/pdf/Data%20Sheets/Semtech%20PDFs/SX1280-81_Rev3.2_Mar2020.pdf

## Required interfaces (to be designed)

The first implementation should define a narrow radio interface around:

- `begin(config)`
- `startReceive()`
- `startTransmit(payload, length)`
- `readReceived(payload, capacity)`
- `getTxState()`
- `getRxMetadata()`
- `sleep()` / `standby()`

Names are illustrative; they are not implemented API commitments.

## Reliability requirements

- Bound every queue and packet length.
- Use explicit radio states and bounded timeouts.
- Do not block the mesh event loop while waiting for radio completion.
- Treat CRC/FEC failures as failed reception, not valid packets.
- Prevent duplicate forwarding across both radio paths.
- Record counters without logging secrets or private packet contents.
- Make configuration invalidity fail closed to a safe radio-disabled state.
# Diagnostic Frame Format

**Status: experimental internal test envelope. This is not a MeshCore packet format.**

The diagnostic frame is a bounded application-level envelope for raw FLRC bench tests. It provides a sequence number, payload length, version marker, and software checksum so host tests and future hardware tests can identify malformed diagnostic packets consistently.

## Wire layout

All multi-byte integers are little-endian.

| Offset | Size | Field | Value / rule |
|---:|---:|---|---|
| 0 | 1 | Magic 0 | 0x4E ('N') |
| 1 | 1 | Magic 1 | 0x58 ('X') |
| 2 | 1 | Version | 1 |
| 3 | 1 | Flags | Must be zero in version 1 |
| 4 | 2 | Sequence | Unsigned 16-bit sequence |
| 6 | 1 | Payload length | 0–118 bytes |
| 7 | N | Payload | Opaque application bytes |
| 7+N | 2 | CRC-16 | CRC-16/CCITT-FALSE, little-endian |

The total encoded size is 9 + N bytes and cannot exceed 127 bytes. The software CRC covers the header and payload, not the CRC field itself. This checksum supplements, and does not replace, the radio's configured hardware CRC.

## API behavior

- `encode_frame` rejects null buffers, oversized payloads, and insufficient output capacity.
- `decode_frame` rejects invalid magic, unsupported version/flags, truncated or overlong packets, length mismatches, and checksum failures.
- A successful decode returns a non-owning payload view into the caller's input buffer. That input must remain alive and unchanged while the view is used.
- Empty diagnostic payloads are allowed by this envelope. This does not change SX128x FLRC PHY packet-length constraints or the production mesh packet format.

## Scope and compatibility

This envelope exists only for NOTORYX development diagnostics. Do not send it to production MeshCore nodes, do not interpret it as a MeshCore header, and do not use it to modify or wrap encrypted MeshCore packets. Any future production transport must be designed against the actual upstream packet lifecycle and compatibility tests.

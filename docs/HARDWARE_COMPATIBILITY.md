# Hardware Compatibility Matrix

**No board is currently certified or verified for NOTORYX FLRC.**

A board is FLRC-capable only when its exact radio IC and RF path support SX128x FLRC and its wiring/firmware are validated. A matching MCU or product family is not enough.

| Candidate from project planning | Radio family in inspected upstream MeshCore build | FLRC status | Required action |
|---|---|---|---|
| RAK3401 | SX1262 | Not native FLRC | Identify a separate SX128x module/board arrangement; verify pinout and simultaneous-radio feasibility |
| RAK13302 | SX1262 + SKY66122 booster (902–928 MHz variant documented) | Not native FLRC | Treat as a high-power sub-GHz LoRa module, not an FLRC radio; may be evaluated as the LoRa side of a separate dual-radio design |
| RAK4631 | SX1262 | Not native FLRC | Do not mark as native FLRC; investigate only as LoRa side of a dual-radio design |
| Heltec V3 | SX1262 | Not native FLRC | Exact revision and radio must be checked; not native FLRC based on standard target |
| Heltec V4 | SX1262 | Not native FLRC | Exact revision and radio must be checked; not native FLRC based on standard target |
| Seeed T1000-E | LR1110 | Not native FLRC | Not native FLRC based on standard target; investigate only as a LoRa-side node |

## Evidence required before adding a build target

For each candidate, record:

1. Manufacturer and exact model/revision.
2. Radio IC marking and datasheet.
3. Schematic and radio module pinout.
4. SPI bus, chip-select, BUSY, DIO/IRQ, RESET, TCXO, and RF-switch pins.
5. RF front-end and antenna characteristics for 2.4 GHz.
6. Supply voltage, peak TX current, and thermal limits.
7. MCU family, flash/RAM capacity, bootloader, and programming method.
8. Region-specific frequency/power constraints.
9. Bench evidence: initialization, TX/RX, CRC/FEC, packet loss, and power.

## Upstream evidence

The inspected upstream MeshCore target configurations identify RAK3401 and RAK4631 as CustomSX1262 targets, Heltec V3/V4 as SX1262 targets, and T1000-E as LR1110. The upstream common PlatformIO flags also exclude SX128X from RadioLib.

This matrix describes those upstream firmware configurations; it does not substitute for checking the physical board revision or a separately attached radio module.

## Support status policy

- **Proposed:** Candidate only; not verified.
- **Bench verified:** Radio initialization and raw packet exchange pass on physical hardware.
- **Build supported:** Reproducible firmware build for the exact board revision.
- **Mesh validated:** Mesh packet and role behavior pass the integration test suite.
- **Release supported:** Firmware is published with checksums, flashing instructions, and known limitations.

## References

- RAKwireless RAK13302 product documentation: https://docs.rakwireless.com/product-categories/wisblock/rak13302/ — identifies the module as SX1262 plus SKY66122 and specifies sub-GHz LoRa operation.
- RAKwireless RAK13302 installation guide: https://docs.rakwireless.com/product-categories/wisblock/rak13302/installation-guide/ — describes the module's WisBlock Core, SPI, and power requirements.
- Upstream MeshCore firmware: https://github.com/meshcore-dev/MeshCore — inspected PlatformIO target definitions and common radio build flags.
- Semtech SX1280/SX1281 datasheet: https://media.digikey.com/pdf/Data%20Sheets/Semtech%20PDFs/SX1280-81_Rev3.2_Mar2020.pdf — primary reference for FLRC radio capabilities.

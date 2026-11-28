# ESP32 24 V Fan Controller — Revision 4

**Designed by Kacem Ben Messaoud.**

An ESP32-DevKitC based controller that switches a 24 V DC fan through a relay according to the temperature measured by an on-board Sensirion SHT40. The 24 V fan branch is protected by a TI TPS26600 eFuse. This repository holds the native KiCad 10 project, the manufacturing data and the ESP32 firmware.

| | |
|---|---|
| **Status** | **DESIGN CANDIDATE — review package v2.1, not released for fabrication.** No board has been built or tested. The firmware has been compiled and host-tested but has not run on hardware. |
| **Board** | 2 layers, FR-4 1.6 mm, 1 oz copper, ENIG, 100.0 × 76.5 mm |
| **KiCad** | 10.0.6 |
| **PCB** `ESP32_24V_Fan_Controller_Rev4.kicad_pcb` | SHA-256 `f7a706867ee72e2ebd60052380d05802d23b63fce98d2346999b14cd8aa03c94` |
| **Schematic** `ESP32_24V_Fan_Controller_Rev4.kicad_sch` | SHA-256 `18a94dfe09fa0db1648f5dd25e99c6dfc22689d94188b92f1dcf82113a5b36d4` |
| **Verification** | [`FILE_VERIFICATION_REPORT.md`](FILE_VERIFICATION_REPORT.md) |
| **Integrity** | [`SHA256SUMS.txt`](SHA256SUMS.txt): run `shasum -a 256 -c SHA256SUMS.txt` from the repository root |

## Package v2.1
Package v2.1 differs from the verified v2 review package by one front-silkscreen text only: **"DESIGNED BY KACEM BEN MESSAOUD"**, placed above the board title line.
- Only `Gerbers/Silkscreen/ESP32_24V_Fan_Controller_Rev4-F_Silkscreen.gto` and the ordering archive changed.
- All other Gerber, drill and job files are the v2 files, byte for byte.
- Copper, routing, footprints, components, BOM and pick-and-place data are unchanged.
- Details and hashes: [`Gerbers/Package_v2.1_GENERATED_FROM.txt`](Gerbers/Package_v2.1_GENERATED_FROM.txt).

## Repository contents
```text
├── CAD/KiCad_Rev4/
│   ├── Project/                         ← open ESP32_24V_Fan_Controller_Rev4.kicad_pro
│   │   ├── ESP32_24V_Fan_Controller_Rev4.kicad_pro / .kicad_sch / .kicad_pcb / .kicad_dru
│   │   ├── ESP32_24V_Fan_Controller_Rev4.design.json / .placement.json   (design and layout sources)
│   │   ├── sym-lib-table, fp-lib-table  (point to ${KIPRJMOD}/libs)
│   │   └── libs/
│   │       ├── EC_ESP32_FAN.kicad_sym   (project symbols)
│   │       ├── EC_ESP32_FAN.pretty/     (10 project footprints)
│   │       └── EC_ESP32_FAN.3dshapes/   (model inventory; parts intentionally without a model)
│   └── 3D_Models/                       ← the 19 KiCad-library STEP models the board uses
├── Gerbers/
│   ├── Copper/          F_Cu .gtl, B_Cu .gbl
│   ├── Solder_Mask/     F_Mask .gts, B_Mask .gbs
│   ├── Silkscreen/      F_Silkscreen .gto, B_Silkscreen .gbo
│   ├── Solder_Paste/    F_Paste .gtp, B_Paste .gbp
│   ├── Board_Outline/   Edge_Cuts .gm1
│   ├── Drill_Files/     PTH .drl, NPTH .drl, PDF drill maps
│   ├── ESP32_24V_Fan_Controller_Rev4-job.gbrjob
│   ├── ESP32_24V_Fan_Controller_Rev4_Gerber_Drill_v2.1.zip   ← flat archive for ordering (same 12 files)
│   ├── Package_v2.1_GENERATED_FROM.txt   (v2.1 provenance: board hash, changed file, checks)
│   ├── Package_v2_MANIFEST.sha256        (original v2 package manifest, unchanged)
│   └── Package_v2_GENERATED_FROM.txt     (board/schematic hashes the v2 package was made from)
├── Assembly/
│   ├── BOM/                Rev4_BOM_review.csv (all parts, DNP column), Rev4_BOM_assembly_fitted_only.csv
│   ├── Pick_and_Place/     Rev4_pos_SMD_top.csv (13 SMD), Rev4_pos_all_fitted.csv (33 parts)
│   └── Assembly_Drawings/  top fab, top silk+fab, bottom (PDF), Rev4_Assembly_Notes.md
├── Firmware/
│   ├── Source/fan_controller/   Arduino-ESP32 sketch (fan_controller.ino, config.h, fan_logic.h, sensor_*.h)
│   ├── Tests/                   host unit tests (C++11)
│   ├── README.md                pin map, behaviour, build and flashing instructions
│   └── Product_Limitations.md
├── Test_Reports/Firmware/  firmware build record and verification
├── Documentation/          fabrication requirements, DFM questions, schematic PDF, PCB layer plots PDF
├── FILE_VERIFICATION_REPORT.md
├── SHA256SUMS.txt
└── README.md
```

**Library layout:** the project symbol and footprint libraries stay in `Project/libs/`. The project's library tables reference `${KIPRJMOD}/libs/…`, and moving the libraries would require editing those tables.

## Opening the KiCad project
1. Install **KiCad 10** (the files use the KiCad 10 format; they were made with 10.0.6).
2. Open `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.kicad_pro`. The project libraries resolve automatically, and the footprints are also embedded in the board.
3. **3D view:** the board references its models as `${KICAD10_3DMODEL_DIR}/…`.
   - With a standard KiCad 10 installation they load from KiCad's own library.
   - **Without** the KiCad 3D library (or on an offline machine), point the variable at the bundled models: in KiCad, *Preferences → Configure Paths*, set `KICAD10_3DMODEL_DIR` to the absolute path of `CAD/KiCad_Rev4/3D_Models`.
4. KiCad creates local `.kicad_prl` and `.history/` files when the project is opened. They are ignored by Git.

**Read-only checks:**
```sh
cd CAD/KiCad_Rev4/Project
kicad-cli sch erc --severity-all ESP32_24V_Fan_Controller_Rev4.kicad_sch
kicad-cli pcb drc --severity-all --schematic-parity ESP32_24V_Fan_Controller_Rev4.kicad_pcb
```

## Firmware
Arduino-ESP32 sketch for an ESP32-DevKitC ("ESP32 Dev Module"): SHT40 over I²C (GPIO21/22), relay driver on GPIO26, hysteresis 30 / 28 °C, fail-safe relay OFF on sensor faults, loop watchdog, CSV log at 115200 baud. Wi-Fi and Bluetooth are disabled by design (limitation PL-1).

```sh
arduino-cli core install esp32:esp32
arduino-cli compile --fqbn esp32:esp32:esp32 --warnings all Firmware/Source/fan_controller
```

See [`Firmware/README.md`](Firmware/README.md) for the pin map, host tests, flashing and open items.

## Ordering boards
- **Fabricator upload:** `Gerbers/ESP32_24V_Fan_Controller_Rev4_Gerber_Drill_v2.1.zip`. It holds the 9 Gerber layers, the 2 Excellon files and the job file in a flat structure.
- **Specification:** [`Documentation/Rev4_Fabrication_Requirements.md`](Documentation/Rev4_Fabrication_Requirements.md).
- **Before ordering:** obtain written answers to [`Documentation/Rev4_DFM_Questions_for_Fabricator_and_Assembler.md`](Documentation/Rev4_DFM_Questions_for_Fabricator_and_Assembler.md). The key points are the 0.30 mm thermal vias with a 0.15 mm ring, the mask web at the 0.20 mm U4 pin gaps, and the U4 PowerPAD paste pattern.
- **Silkscreen:** the board carries "DESIGN CANDIDATE - NOT FOR FAB". The data is a review package, not a formal release.

## Assembly rules
- **R6 must not be fitted (DNP).** It bypasses D8 and U4 and removes all fan protection. It is absent from the fitted BOM and the pick-and-place files.
- **D5 = onsemi MUR120G, D8 = onsemi MUR220G, D6 = onsemi 1N5819G.** They share the DO-41 body, so check the marking at insertion.
- **D7 = Vishay SMBJ30CA-E3/52** (bidirectional TVS).
- **U4 = TI TPS26600PWPR.** MSL 2; X-ray the PowerPAD on first articles.
- **SHT40 (U2):** last reflow, no wash.
- **Before first power:** EF_RTN (TP13) to RTN_24V (TP7) must measure > 1 MΩ. **EF_RTN must never be connected to RTN_24V or GND.**

## Known documentation gaps
- `Documentation/ESP32_24V_Fan_Controller_Rev4_PCB_layers.pdf` and `Assembly/Assembly_Drawings/Rev4_assembly_top_silk_fab.pdf` come from the v2 board and do not show the design-credit text. Everything else in them is unchanged.

## Third-party material
- **3D models:** the files in `CAD/KiCad_Rev4/3D_Models/` are unmodified models from the official KiCad 10 3D library. Licence: CC-BY-SA 4.0 with the KiCad library exception (https://kicad.org/libraries/license/).
- **Footprints:** several project footprints are copies or modified copies of KiCad library footprints (same licence).
- **Datasheets:** not included.

## Author
Designed by **Kacem Ben Messaoud**.

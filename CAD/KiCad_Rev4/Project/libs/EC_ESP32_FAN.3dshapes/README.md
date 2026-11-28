# 3D models

**Rule applied:**
- Only existing models from the manufacturer or the official KiCad library are used.
- No self-made approximations.
- A missing model is preferred to an inaccurate one.

**Where the models come from:**
- All models used by the board come from the **KiCad 10 standard 3D library** (`${KICAD10_3DMODEL_DIR}`, installed with KiCad).
- No model file is stored in this folder.
- `UNASSIGNED_MODELS.txt` lists the footprints that intentionally have no model. `../../tools/check_3d_models.py` enforces it.

| Ref | Part | Model | Class | Notes |
|---|---|---|---|---|
| U1 | ESP32-DevKitC-32E | **none for the DevKit**; 2 × KiCad `PinSocket_1x19_P2.54mm_Vertical` for the sockets | sockets: generic | No verified, licensed model of the complete DevKit was found |
| U2 | Sensirion SHT40-AD1B | **none** | missing | No SHT4x model in the KiCad 10 library |
| U3 | Traco TMR 3-2411WI | KiCad `Converter_DCDC_TRACO_TMR-xxxx_THT` | KiCad | Dimensions checked against the Traco TMR 3WI outline drawing: 21.8 × 9.2 × 11.1 mm, pin positions match |
| J1, J2 | Phoenix Contact 1718760 | KiCad `TerminalBlock_Phoenix_MKDS-1,5-2-5.08_1x02_P5.08mm_Horizontal` | KiCad | Dimensions checked against the Phoenix datasheet. The wire-entry side on the real part is still to be confirmed (T12) |
| F1 | Littelfuse 0452 01.5MRL (NANO2) | **none** | missing | No NANO2 452 model in the KiCad 10 library |
| K1 | Omron G5LE-1 DC5 | KiCad `Relay_SPDT_Omron-G5LE-1` | KiCad | 22.5 × 16.5 × 19.1 mm (Omron max 19.0 mm high) |
| C2 | Panasonic EEU-FR1C101 | KiCad `C_Radial_D5.0mm_H11.0mm_P2.00mm` | KiCad, generic | Ø5 × 11 mm = datasheet; no polarity stripe |
| C3 | Panasonic EEU-FR1H101 | KiCad `C_Radial_D8.0mm_H11.5mm_P3.50mm` | KiCad, generic | Ø8 × 11.5 mm nominal; no polarity stripe |
| U4 | TI TPS26600PWPR | KiCad `HTSSOP-16-1EP_4.4x5mm_P0.65mm_EP3.4x5mm_Mask2.66x2.46mm` | KiCad, package | Package model |
| Other parts | resistors, diodes, Q1, C1, C4–C6, J4, JP1 | KiCad package models of their footprints | KiCad, generic | — |

**Licensing:** KiCad library models are CC-BY-SA 4.0 with the KiCad library exception. They are not manufacturer-approved models.

**To complete the missing models:**
1. Obtain manufacturer models (for example through the manufacturers' CAD portals) for the SHT40, the NANO2 452 fuse and the DevKitC.
2. Check their dimensions and licence.
3. Place them in this folder and reference them as `${KIPRJMOD}/libs/EC_ESP32_FAN.3dshapes/<file>`.
4. Update this table and `UNASSIGNED_MODELS.txt`.

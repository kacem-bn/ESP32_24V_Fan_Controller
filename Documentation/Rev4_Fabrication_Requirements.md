# Rev 4 PCB fabrication and assembly requirements (2026-11-28)

**DESIGN CANDIDATE — NOT FOR FAB.** This file is the specification any fabricator or assembler must confirm **before** an order. No fabricator has been chosen. This is not an order and not a release.

**Base document:** Rev 3 requirements of 2026-11-27, which are kept unchanged in `../02_KiCad_Rev3/`. Rev 4 changes are marked **[Rev 4]**.

**Source tags:**
- [M]: measured from the board file.
- [R]: project requirement.
- [G]: manufacturer document.

## Bare board
| Item | Requirement | Source |
|---|---|---|
| Layers | 2 (F.Cu, B.Cu) | [M] |
| Material | FR-4, Tg 130 °C or higher (150 °C preferred) | [R] |
| Thickness | 1.6 mm ±10 % | [M] |
| Outline | 100.0 x 76.5 mm; internal L-shaped 1.0 mm slot at the SHT40 (non-plated) | [M] |
| Copper weight | 1 oz (35 µm) finished, outer layers, minimum | [R] |
| Min track / space | 0.25 mm / 0.20 mm. Inside the 24 V domain: 0.30 mm. Between the 24 V and logic domains: 2.0 mm. **[Rev 4]** Between adjacent U4 pins: 0.20 mm (TI PWP0016A land pattern, 0.65 mm pitch, 0.45 mm pads). U4 control nets (EF_CTL): 0.25 mm / 0.20 mm | [M] DRC rules |
| **[Rev 4]** Solder-mask web | Required between the U4 pins (0.20 mm copper gap). The fabricator must state its minimum mask web; if it cannot hold one, this must be reported **before** order (affects IPC-2221B coated/uncoated spacing) | [R] |
| Copper to edge | 0.5 mm min | [M] |
| Drills (finished) | Routed vias 0.40 mm. **[Rev 4]** U4 thermal vias 0.30 mm (9, in the PowerPAD land, 0.6 mm pad, 0.15 mm annular ring). PTH 0.80, 1.00, 1.10, 1.40. NPTH 3.20 (4). Exact counts: drill files / `08_reports` | [M] |
| Finished-hole tolerance | ±0.08 mm or better for PTH. The 1.40 mm terminal holes must accept a 0.9 x 0.9 mm pin. The 1.10 mm D5/D6/**D8** holes take leads of 0.71–0.86 mm (onsemi MUR120 / 1N5819) | [R][G] |
| Hole plating | IPC-6012 Class 2: 20 µm average, 18 µm minimum | [R] |
| Annular ring | Via 0.20 mm (thermal vias 0.15 mm); PTH at least 0.35 mm | [M] |
| Solder mask | Both sides, LPI. Routed vias tented. 1:1 mask openings. **[Rev 4]** U4 PowerPAD: mask-defined 3.3 x 3.3 mm opening on a 3.4 x 5.0 mm copper land; the centre row of 3 thermal vias lies inside the opening (not tented), the outer 6 under the mask. Via plugging or tenting under the pad: fabricator / assembler to advise (solder wicking) | [M][G] TI PWP0016A |
| Surface finish | **ENIG** (SHT40 DFN-4, SOT-23, **HTSSOP-16 PowerPAD**) | [R] |
| Silkscreen | Top only, white, minimum text 0.8 mm, at least 0.4 mm from the edge | [M] |
| Electrical test | 100 % flying-probe net test against the netlist | [R] |
| Marking | "ESP32 24V FAN CTRL REV4 - DESIGN CANDIDATE - NOT FOR FAB" until a formal release replaces it | [R] |

## Assembly
| Item | Requirement |
|---|---|
| SMT (top only) | U2 SHT40-AD1B; F1 0452 01.5MRL; Q1 SI2302CDS-T1-GE3; D7 SMBJ30CA-E3/52 (bidirectional, no polarity). **[Rev 4]** U4 TI TPS26600PWPR (HTSSOP-16 PowerPAD, MSL 2 / 260 °C per TI); D9 onsemi MBRS1100T3G (SMB, **cathode band to FAN_POS / U4 side, pad 1**); R9 ERA-3AEB5361V, R10 and R12 ERA-3AEB103V, R11 ERA-3AEB2323V (Panasonic 0603 0.1 % 25 ppm/K); **[final review 2026-11-28]** C4 Vishay VJ1210Y474KXBAT (470 nF 100 V X7R **1210**), C5 VJ1206Y274KXBAT (270 nF 100 V X7R 1206), C6 VJ0603Y473KXAAC (47 nF 50 V X7R 0603). File: `Rev4_pos_SMD_top.csv` |
| **[Rev 4]** U4 PowerPAD | Solder fully to the 3.3 x 3.3 mm opening. Paste: 2 windows of 2.9 x 1.0 mm (about 53 %); TI's example is 100 % at 0.125 mm. **Assembler to confirm.** X-ray of U4 on first articles (voiding under the PowerPAD) |
| **[Rev 4]** MSL | U4 is MSL 2 (1 year floor life at ≤ 30 °C / 60 %RH, TI addendum). Bake per J-STD-033 if exceeded |
| Paste / stencil | No-clean, Type 3 or finer (Type 4 suggested). Stencil 0.10–0.125 mm (assembler to confirm with U2 and U4) |
| Reflow | J-STD-020 Pb-free, peak 260 °C or less; U2 in the last reflow cycle (Sensirion) |
| Wash | **None** (SHT40) |
| THT | Hand or selective soldering after reflow. **[Rev 4]** D5 = onsemi **MUR120G**; **D8 = onsemi MUR220G** (final review 2026-11-28: 2 A for the eFuse current-limit case); D6 = 1N5819G (Schottky). All three have the same DO-41 body and are told apart only by the marking: **do not swap them**. Band = K = pad 1 |
| DevKit sockets | 2 x Samtec SSW-119-01-T-S |
| **[Rev 4]** Not fitted | **R6 = DNP.** Fitting R6 bypasses D8 and U4 and removes all fan protection; it must not appear in the normal assembly configuration (it is DNP in the BOM and absent from the position files). TP1–TP14 are test pads |

## Files
Review package: `06_Manufacturing/Rev4_REVIEW_PACKAGE_NOT_RELEASED_2026-11-28_v2/` (final review; the first package is superseded). Its `GENERATED_FROM.txt` holds the board SHA-256 the package was made from.

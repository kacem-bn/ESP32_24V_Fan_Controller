# Rev 4: DFM questions for the fabricator and assembler (2026-11-28)

**Status:**
- DESIGN CANDIDATE — NOT FOR FAB.
- **No fabricator or assembler has been selected or contacted. Nothing in this sheet is an approval.** Each "Answer" field is empty until a supplier replies in writing.

**Data package:**
- Folder: `06_Manufacturing/Rev4_REVIEW_PACKAGE_NOT_RELEASED_2026-11-28_v2/`.
- Board SHA-256: `87bce66a…`.
- Contents: Gerber X2, Excellon PTH/NPTH, position files, BOM.

**Board summary:**
| Item | Value |
|---|---|
| Layers, size, thickness | 2 layers, 100.0 x 76.5 mm, 1.6 mm FR-4 |
| Smallest copper features | 0.25 mm track / 0.20 mm space |
| Drills (PTH) | 9 x 0.30 mm, 30 x 0.40 mm, 29 x 0.80 mm, 45 x 1.00 mm, 6 x 1.10 mm, 9 x 1.40 mm |
| Drills (NPTH) | 4 x 3.20 mm |
| Parts | 13 SMT (top only) and about 20 THT parts; R6 is not fitted |

| # | Topic | Our data / requirement | Question | Answer (supplier) |
|---|---|---|---|---|
| 1 | **0.30 mm thermal vias** | 9 PTH, finished 0.30 mm, 0.60 mm pad (0.15 mm annular ring), 1.2 x 1.9 mm grid in the U4 PowerPAD land (`04_gerbers_drill/…-PTH.drl`, tool 0.300) | Can you drill and plate 0.30 mm finished holes with a 0.15 mm annular ring on 1.6 mm FR-4 (aspect ratio 5.3:1)? What finished-hole tolerance applies? | |
| 2 | **Thermal via tenting or filling** | Centre column of 3 vias lies inside the 3.3 x 3.3 mm solder-mask opening (exposed, under paste-free strips). Outer 6 vias are under solder mask (tented by mask) | Do you recommend leaving the 3 exposed vias open, tenting from the bottom, or plugging/filling (IPC-4761 type)? What is the cost/lead-time impact of via fill? | |
| 3 | **U4 exposed-pad paste pattern** | U4 = TI TPS26600PWPR (HTSSOP-16 PowerPAD, TI PWP0016A). Pad paste 1:1 (1.5 x 0.45 mm). PowerPAD: 2 windows of 2.9 x 1.0 mm (about 53 % of the 3.3 x 3.3 mm opening), placed between the via columns. TI's example is 100 % at 0.125 mm stencil and says the assembly site may differ | Is 53 % coverage acceptable to your process, or do you want a different window pattern / stencil thickness (0.10 or 0.125 mm)? We will change F.Paste if requested | |
| 4 | **U4 thermal-pad soldering and reflow** | TI: MSL 2 (1 year at ≤ 30 °C / 60 %RH), 260 °C peak, NiPdAu leads. Board finish ENIG. The same board carries the Sensirion SHT40 (no wash, must be in the last reflow) | Can you reflow U4 with acceptable PowerPAD voiding (please state your void criterion; we ask for X-ray on first articles)? Any bake requirement for the MSL-2 part? | |
| 5 | **0.2 mm pin-spacing solder mask** | U4 pins: 0.45 mm pads at 0.65 mm pitch → 0.20 mm copper gap; mask openings 1:1 (0 expansion). Needs a solder-mask web between pins | What is your minimum solder-mask web / dam? If 0.20 mm cannot hold a web, will you gang-relieve the mask (please tell us, because it affects spacing between 24 V nets on adjacent pins)? | |
| 6 | **Copper thickness and plating** | 1 oz (35 µm) finished outer copper minimum; hole plating IPC-6012 Class 2 (20 µm average, 18 µm minimum); ENIG | Confirm 1 oz finished (not 0.5 oz base + plate), Class 2 plating, ENIG thickness ranges | |
| 7 | **DO-41 / axial assembly** | D5 onsemi MUR120G, D8 onsemi MUR220G, D6 onsemi 1N5819G, D1 Vishay 1N4148 (DO-35): horizontal, body on board, 10.16 mm (DO-41) / 7.62 mm (DO-35) pitch, 1.10 mm holes for 0.71–0.86 mm leads. **D5, D8 and D6 have identical bodies and differ only in marking: do not swap them** | Can you form and insert at 10.16 mm pitch with the body on the board, and verify marking (MUR120 / MUR220 / 1N5819) at insertion? Hand or selective solder after reflow? | |
| 8 | **Other THT** | Terminal blocks Phoenix 1718760 (1.40 mm holes, 0.9 x 0.9 mm pins), relay Omron G5LE-1, Traco TMR 3-2411WI, Samtec SSW-119-01-T-S sockets, electrolytics | Any hole-size or lead-length concern? | |
| 9 | **Enclosure and mounting holes** | 4 x M3 NPTH 3.20 mm at (4, 4.5), (96, 4.5), (4, 72.5), (96, 72.5) mm from the board's top-left corner. Copper-free 8 mm rings around them. **No enclosure is defined yet** | What NPTH position and diameter tolerance do you hold (we assume ±0.1 mm)? Routed outline tolerance? (The enclosure itself is an open project decision) | |
| 10 | **Not fitted** | R6 is DNP; it is absent from the assembly BOM (`Rev4_BOM_assembly_fitted_only.csv`) and the position files | Please confirm your BOM/CPL import honours the DNP | |
| 11 | **Marking** | Silkscreen "ESP32 24V FAN CTRL REV4 - DESIGN CANDIDATE - NOT FOR FAB" | No action: the board is not released | |

**Supplier details to record with the answers:** company, contact, date, the quotation/DFM reference, and the board hash quoted.

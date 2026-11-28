# File verification report — ESP32 24 V Fan Controller Rev 4 design files

**Date:** 2026-11-28.

**Tool:** KiCad 10.0.6 (`kicad-cli`).

**Scope:** copy and verification only.
- No PCB, schematic, footprint, symbol or BOM was modified.
- No new revision was created, and no Gerber file was re-exported into this folder.
- The source project and the v2 manufacturing package were re-hashed after the work: 173 of 173 files are unchanged.

## 1. Result summary
| # | Check | Result |
|---|---|---|
| 1 | Copied schematic opens | **PASS:** ERC on the copy (`--severity-all`) gives 0 errors, 0 warnings. Netlist export succeeds |
| 2 | Copied PCB opens | **PASS:** DRC on the copy (`--severity-all --schematic-parity`, no refill, no save) gives 0 violations, 0 unconnected pads, 0 footprint errors, 0 parity issues |
| 3 | Footprints and symbols resolve | **PASS:**<br>- 21 schematic symbols: all resolve (project library `EC_ESP32_FAN` or KiCad 10 standard libraries); the schematic also embeds them;<br>- 23 footprints: all resolve (10 from `libs/EC_ESP32_FAN.pretty`, 13 from the KiCad 10 standard libraries); also embedded in the board;<br>- 19 of 19 3D models are present in `CAD/KiCad_Rev4/3D_Models/`, and a test render with `KICAD10_3DMODEL_DIR` pointed at that folder loaded them |
| 4 | D5 = MUR120G | **PASS:** schematic MPN MUR120G; PCB value MUR120 |
| 5 | D7 = SMBJ30CA | **PASS:** schematic MPN SMBJ30CA-E3/52; PCB value SMBJ30CA |
| 6 | D8 = MUR220G | **PASS:** schematic MPN MUR220G; PCB value MUR220; BOMs list MUR220G |
| 7 | U4 = TPS26600PWPR | **PASS:** schematic MPN and PCB value TPS26600PWPR |
| 8 | R6 unfitted | **PASS:**<br>- schematic: DNP;<br>- PCB attributes: `dnp`, `exclude_from_pos_files`;<br>- absent from `Rev4_BOM_assembly_fitted_only.csv` (30 lines), `Rev4_pos_all_fitted.csv` (33 parts) and `Rev4_pos_SMD_top.csv` (13 parts);<br>- listed as DNP in `Rev4_BOM_review.csv` |
| 9 | All Gerbers and drill files exist | **PASS:**<br>- 9 Gerber layers: F/B Cu, F/B Mask, F/B Silkscreen, F/B Paste, Edge_Cuts;<br>- PTH and NPTH Excellon files, 2 drill maps, job file |
| 10 | SHA-256 against the original v2 package | **PASS:** all 26 copied package files match the package `MANIFEST.sha256`. The copied manifest and `GENERATED_FROM.txt` are byte-identical to the package's. The zip archive contains the 12 Gerber/drill/job files, each matching the manifest |
| 11 | CAD and Gerbers are the same Rev 4 design | **PASS:**<br>- the copied board and schematic hashes equal `GENERATED_FROM.txt` (board `87bce66a…`, schematic `18a94dfe…`);<br>- a scratch re-export from the copied board (outside this folder, same options as the package script) is identical to the copied Gerber and drill files in all 12 files, apart from the creation-date lines |

**KiCad side files:**
- After the checks, the copied board and schematic hashes were re-verified: they are unchanged.
- The `.kicad_prl` file that `kicad-cli` creates was removed.

## 2. Dependencies
| Dependency | Status |
|---|---|
| Project symbol library `libs/EC_ESP32_FAN.kicad_sym` | Included |
| Project footprint library `libs/EC_ESP32_FAN.pretty` (10 footprints) | Included |
| `sym-lib-table`, `fp-lib-table` (`${KIPRJMOD}/libs/…`) | Included, unchanged |
| Design rules `.kicad_dru`, net classes in `.kicad_pro` | Included |
| KiCad standard symbols and footprints (`Device`, `Diode_THT`, `Package_SO`, …) | Not copied as libraries. Embedded in the schematic and board, so the project opens without them. They are available in any KiCad 10 installation |
| 3D models (19 KiCad-library STEP files) | Included in `CAD/KiCad_Rev4/3D_Models/` with the library folder structure. The board references `${KICAD10_3DMODEL_DIR}` (see README) |

**Missing or intentional gaps (no file missing for opening, DRC or manufacturing):**
- **No 3D model** exists for the ESP32-DevKitC itself (its sockets are modelled), the SHT40 (U2) or the NANO2 fuse (F1). This is by design: no verified, licensed model was available. They are listed in `libs/EC_ESP32_FAN.3dshapes/UNASSIGNED_MODELS.txt`.
- **Datasheet fields:** the schematic `Datasheet` fields point to relative paths in the original project's datasheet archive (`01_Reference_Datasheets/…`), which is not part of this folder. This is informational only.
- **Text in the ESP32-DevKitC symbol description:** it names a legacy library nickname from the symbol's import. The frozen design files were not edited.
- **Not included:** the KiCad build and verification scripts of the original project. They are not needed to open, check or manufacture the design.
- **Original package file not copied:** the package `MANIFEST.sha256` also covers a 3D render (`07_3d/Rev4_3D_iso.png`) that was not copied here. That file in the original package no longer matches its manifest entry: it was re-saved by an image viewer on 2026-11-28 at 20:21. This affects no CAD or manufacturing file.

## 3. Copied files and hashes
**Result column:**
- **IDENTICAL:** byte-identical to its source.
- **MANIFEST MATCH:** hash present in the v2 package `MANIFEST.sha256`.
- **NEW:** written for this folder.

`README.md`, this report and `SHA256SUMS.txt` are new files and are not listed.

| File | SHA-256 | Source | Result |
|---|---|---|---|
| `Assembly/Assembly_Drawings/Rev4_Assembly_Notes.md` | `5bef3bda37b55168ac94c5eb2bbc43cf772da8faa7ca26ed8ef2fd2bae65cd90` | package 05_assembly/Rev4_Assembly_Notes.md | MANIFEST MATCH |
| `Assembly/Assembly_Drawings/Rev4_assembly_bottom.pdf` | `3dd28b95879dbf0b8c93647f2ec51ac165f3da43b52116bce25429e8d6d54a51` | package 05_assembly/Rev4_assembly_bottom.pdf | MANIFEST MATCH |
| `Assembly/Assembly_Drawings/Rev4_assembly_top_fab.pdf` | `f67fd8947d3648c2eed60c3ce6d6c67899bdb5c770acd6aeef509a1c2cf25b6a` | package 05_assembly/Rev4_assembly_top_fab.pdf | MANIFEST MATCH |
| `Assembly/Assembly_Drawings/Rev4_assembly_top_silk_fab.pdf` | `bc9f7a577291c0e71d89d107520c6d5dc51a022193ddc7a7eb9eedffd190da14` | package 05_assembly/Rev4_assembly_top_silk_fab.pdf | MANIFEST MATCH |
| `Assembly/BOM/Rev4_BOM_assembly_fitted_only.csv` | `9f18af5cefd5092b197a48882d43d42a8e07399e83c4839b3c8e0a970d317425` | package 03_bom/Rev4_BOM_assembly_fitted_only.csv | MANIFEST MATCH |
| `Assembly/BOM/Rev4_BOM_review.csv` | `80e1e49dbf52cdfd83a3f42f1c243f979d06ba08d9bdee0344acc6a8c97a17af` | package 03_bom/Rev4_BOM_review.csv | MANIFEST MATCH |
| `Assembly/Pick_and_Place/Rev4_pos_SMD_top.csv` | `a411b28f48e4df37c029ce56d4c884f9af0741c21ef0d3cf1a52c46a1a838120` | package 06_pick_and_place/Rev4_pos_SMD_top.csv | MANIFEST MATCH |
| `Assembly/Pick_and_Place/Rev4_pos_all_fitted.csv` | `170b7ad550ee12e097d02f585760ac861663f9749916d6130e9ce8372d100341` | package 06_pick_and_place/Rev4_pos_all_fitted.csv | MANIFEST MATCH |
| `CAD/KiCad_Rev4/3D_Models/Capacitor_SMD.3dshapes/C_0603_1608Metric.step` | `4857b3dc717675bf1fb22edda622ac3b3ae03cf44d81eefaf3fa3ba3a86d84c1` | KiCad 10 library: Capacitor_SMD.3dshapes/C_0603_1608Metric.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Capacitor_SMD.3dshapes/C_1206_3216Metric.step` | `11e948c72c90e2b6322436b72745f40ff4e8ba0da64fb2a0df943dfa61e89c1a` | KiCad 10 library: Capacitor_SMD.3dshapes/C_1206_3216Metric.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Capacitor_SMD.3dshapes/C_1210_3225Metric.step` | `f8510481c5044113cf49b0fa6dd54ddab9224508bd6808e1afab8ef0cefdefc9` | KiCad 10 library: Capacitor_SMD.3dshapes/C_1210_3225Metric.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Capacitor_THT.3dshapes/C_Disc_D5.0mm_W2.5mm_P5.00mm.step` | `5739d7f7288da1879d2a2e4a8d7f4d1ac5e5ad712d777b40e647ec559cf8ecba` | KiCad 10 library: Capacitor_THT.3dshapes/C_Disc_D5.0mm_W2.5mm_P5.00mm.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Capacitor_THT.3dshapes/C_Radial_D5.0mm_H11.0mm_P2.00mm.step` | `9ebfb7412d5016235f545a48eb60ee09129f720ad228a4709e32a307481ce89f` | KiCad 10 library: Capacitor_THT.3dshapes/C_Radial_D5.0mm_H11.0mm_P2.00mm.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Capacitor_THT.3dshapes/C_Radial_D8.0mm_H11.5mm_P3.50mm.step` | `9b7ef14127e06ddd7347e36a764cd602f99204397a0c05078f0cf245eec01d64` | KiCad 10 library: Capacitor_THT.3dshapes/C_Radial_D8.0mm_H11.5mm_P3.50mm.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Connector_PinHeader_2.54mm.3dshapes/PinHeader_1x02_P2.54mm_Vertical.step` | `ea4d0799007ebdd3945072bf255d673d2fe87eb05fda85fd8d7993ad9397da41` | KiCad 10 library: Connector_PinHeader_2.54mm.3dshapes/PinHeader_1x02_P2.54mm_Vertical.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Connector_PinHeader_2.54mm.3dshapes/PinHeader_1x05_P2.54mm_Vertical.step` | `f03b716e453f6d4f2a111a227c671d96f92708e72a5a663cd4889296d021f4c3` | KiCad 10 library: Connector_PinHeader_2.54mm.3dshapes/PinHeader_1x05_P2.54mm_Vertical.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x19_P2.54mm_Vertical.step` | `0af41344242feb15b748964c82325c9162056021f27df6085bed1b6faf1507b1` | KiCad 10 library: Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x19_P2.54mm_Vertical.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Converter_DCDC.3dshapes/Converter_DCDC_TRACO_TMR-xxxx_THT.step` | `b1b8f0652d5dafc29c3e3028bfa597285a71eff2e5a0c0659d021cb366ad17ad` | KiCad 10 library: Converter_DCDC.3dshapes/Converter_DCDC_TRACO_TMR-xxxx_THT.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Diode_SMD.3dshapes/D_SMB.step` | `029466277d91e9f5492556be93e46611049e07115c7913880c547afa96058ed4` | KiCad 10 library: Diode_SMD.3dshapes/D_SMB.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Diode_THT.3dshapes/D_DO-35_SOD27_P7.62mm_Horizontal.step` | `9704292191fcb13b3dfc88c1e572df18313ac20023bb230486c878d8dddfdb54` | KiCad 10 library: Diode_THT.3dshapes/D_DO-35_SOD27_P7.62mm_Horizontal.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Diode_THT.3dshapes/D_DO-41_SOD81_P10.16mm_Horizontal.step` | `c3e23d4b276811b74eecb329bd4480209ad3dbc8cf6e6e3f2a5b542c5ca343c1` | KiCad 10 library: Diode_THT.3dshapes/D_DO-41_SOD81_P10.16mm_Horizontal.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Package_SO.3dshapes/HTSSOP-16-1EP_4.4x5mm_P0.65mm_EP3.4x5mm_Mask2.66x2.46mm.step` | `f8217a19e2965bc3617c97b8bb851829f4470fb33a5c50462eb6df0f7cc2cd4a` | KiCad 10 library: Package_SO.3dshapes/HTSSOP-16-1EP_4.4x5mm_P0.65mm_EP3.4x5mm_Mask2.66x2.46mm.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Package_TO_SOT_SMD.3dshapes/SOT-23.step` | `dd5d1711204e1d8d26cd11490923bd84340820baa69538c385a4300ec2539bc0` | KiCad 10 library: Package_TO_SOT_SMD.3dshapes/SOT-23.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Relay_THT.3dshapes/Relay_SPDT_Omron-G5LE-1.step` | `9bd32b9636e07f2c13bab1041f11c781549fd3c1ed30d76d1dcbceb9fde9a6a7` | KiCad 10 library: Relay_THT.3dshapes/Relay_SPDT_Omron-G5LE-1.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Resistor_SMD.3dshapes/R_0603_1608Metric.step` | `1875571c326d0d9e96f36b4efeb8094068ef7619f0a449c781caf0b49c2e5861` | KiCad 10 library: Resistor_SMD.3dshapes/R_0603_1608Metric.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/Resistor_THT.3dshapes/R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal.step` | `46710ac36957e4073ef7e80153823ef7db1ea12932074cb71f43bc4b476a74dc` | KiCad 10 library: Resistor_THT.3dshapes/R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal.step | IDENTICAL |
| `CAD/KiCad_Rev4/3D_Models/TerminalBlock_Phoenix.3dshapes/TerminalBlock_Phoenix_MKDS-1,5-2-5.08_1x02_P5.08mm_Horizontal.step` | `2684469b03d2dd46f26862eb86eb283215344c311dd485db877e7139b5381497` | KiCad 10 library: TerminalBlock_Phoenix.3dshapes/TerminalBlock_Phoenix_MKDS-1,5-2-5.08_1x02_P5.08mm_Horizontal.step | IDENTICAL |
| `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.design.json` | `1d4a6e348edc985d987c0da064754fcfab5a1d2177f83b060e03fcd2f8f1cee0` | 02_KiCad_Rev4/ESP32_24V_Fan_Controller_Rev4.design.json | IDENTICAL |
| `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.kicad_dru` | `e98e2a6d09f048d07beecdb6d5f123e90c9c0728b628be1856b1f5f9a26ef4d8` | 02_KiCad_Rev4/ESP32_24V_Fan_Controller_Rev4.kicad_dru | IDENTICAL |
| `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.kicad_pcb` | `87bce66abc90404e3e72c89a7504026f1a2c611f78f5e2506d6550090e5bbb80` | 02_KiCad_Rev4/ESP32_24V_Fan_Controller_Rev4.kicad_pcb | IDENTICAL |
| `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.kicad_pro` | `65b9626bf1707c7dfa5cb4e09d8ec63c1ce037dcf199fb06bc6cee850a221e84` | 02_KiCad_Rev4/ESP32_24V_Fan_Controller_Rev4.kicad_pro | IDENTICAL |
| `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.kicad_sch` | `18a94dfe09fa0db1648f5dd25e99c6dfc22689d94188b92f1dcf82113a5b36d4` | 02_KiCad_Rev4/ESP32_24V_Fan_Controller_Rev4.kicad_sch | IDENTICAL |
| `CAD/KiCad_Rev4/Project/ESP32_24V_Fan_Controller_Rev4.placement.json` | `852571265931f7ba4c4a2901ec5f4f328be98298f09a22cafc7088d46373ea05` | 02_KiCad_Rev4/ESP32_24V_Fan_Controller_Rev4.placement.json | IDENTICAL |
| `CAD/KiCad_Rev4/Project/fp-lib-table` | `1ddca8dbfb209bf5f12f80415cce24147bd82f1bca78c37e47e5af81cb697b93` | 02_KiCad_Rev4/fp-lib-table | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.3dshapes/README.md` | `f38cea98e8ae3f2470531f00809a6f22b299ffdcfe2d1277b2aac41a315f4249` | new (model inventory) | NEW |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.3dshapes/UNASSIGNED_MODELS.txt` | `e7411a576b8f620e6ec7a306b8b2df63832d4690781f4ef822d3873283111654` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.3dshapes/UNASSIGNED_MODELS.txt | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.kicad_sym` | `2444c8140f4694dffe15a030967a304d0e223805a73dfbc2b0885d7e29f33eec` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.kicad_sym | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/CP_Radial_D5.0mm_P2.00mm.kicad_mod` | `e17e2e84c978071dda2fc888d3c5fb1c6acb35c63fca4fb113b3d7f61b16eeed` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/CP_Radial_D5.0mm_P2.00mm.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/CP_Radial_D8.0mm_P3.50mm.kicad_mod` | `7ad2474b8b2a81db33b9ad126e2606a95f8c18d1bd6e41d4a3da8716e8faf8e7` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/CP_Radial_D8.0mm_P3.50mm.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/Converter_DCDC_Traco_TMR3WI_SIP8.kicad_mod` | `053b5b10196c1623779614a7873d9ec20c85464bccb7a34ae195723131bf87c4` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/Converter_DCDC_Traco_TMR3WI_SIP8.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/ESP32-DevKitC-V4_2x19_P2.54_Row25.40.kicad_mod` | `058557e12ed07ac267f7e2d0214449a192543a95195664448eeea0c95304c383` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/ESP32-DevKitC-V4_2x19_P2.54_Row25.40.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/Fuse_Littelfuse-NANO2-451_453.kicad_mod` | `c539e45cdebd9c763c9ee1e488661f1b9da8b4f400adb0e5d31d980fa9920f7f` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/Fuse_Littelfuse-NANO2-451_453.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/MountingHole_3.2mm_M3_Plain.kicad_mod` | `a2b6ec5d4cc521fac271100264a64d82bb0b90200b1b0defef813ba4fc05980a` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/MountingHole_3.2mm_M3_Plain.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/Relay_SPDT_Omron-G5LE-1_Drill1.4.kicad_mod` | `d2d9c42e91cb046a1fc99cad42a7f6e343ee4c22d964c74142a8252e812c521a` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/Relay_SPDT_Omron-G5LE-1_Drill1.4.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/Sensirion_SHT4x_DFN-4_1.5x1.5mm_P0.8mm.kicad_mod` | `7257af6cec31a63631e46902e10a9607d1cd5cf12006e225f36d9d6af55281ed` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/Sensirion_SHT4x_DFN-4_1.5x1.5mm_P0.8mm.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/TI_PWP0016A_HTSSOP-16-1EP_4.4x5mm_P0.65mm_EP3.4x5mm_Mask3.3x3.3mm_TPS2660.kicad_mod` | `692c1ddcb60d5678de8f7185b31eb4500818af39e3175b18a0efc48c1df22662` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/TI_PWP0016A_HTSSOP-16-1EP_4.4x5mm_P0.65mm_EP3.4x5mm_Mask3.3x3.3mm_TPS2660.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/libs/EC_ESP32_FAN.pretty/TerminalBlock_Phoenix_MKDS-1,5-2-5.08_Drill1.4.kicad_mod` | `c449c646ce3c3044ee24186e7b4dbeed0c962181004180fda5b6cfe0cae7e28f` | 02_KiCad_Rev4/libs/EC_ESP32_FAN.pretty/TerminalBlock_Phoenix_MKDS-1,5-2-5.08_Drill1.4.kicad_mod | IDENTICAL |
| `CAD/KiCad_Rev4/Project/sym-lib-table` | `1bbef1ba96716ec28542a6870701722cac0da472d1b3f587bb1c802e62c16987` | 02_KiCad_Rev4/sym-lib-table | IDENTICAL |
| `Documentation/ESP32_24V_Fan_Controller_Rev4_PCB_layers.pdf` | `8d242fa0b2c8c3a123912f92ee5977e5a761f5431819ed94c778d1be95665137` | package 02_pcb/ESP32_24V_Fan_Controller_Rev4_PCB_layers.pdf | MANIFEST MATCH |
| `Documentation/ESP32_24V_Fan_Controller_Rev4_schematic.pdf` | `a6d260ef09b95573c9aec83d4c959467b9289627f3e7d630c86111313481264e` | package 01_schematic/ESP32_24V_Fan_Controller_Rev4_schematic.pdf | MANIFEST MATCH |
| `Documentation/Rev4_DFM_Questions_for_Fabricator_and_Assembler.md` | `bdb4c1abd82008eea4b18874d93b33bb95aa2bc5dd00e30ab2cbefb9c1e7e624` | package 08_reports/Rev4_DFM_Questions_for_Fabricator_and_Assembler.md | MANIFEST MATCH |
| `Documentation/Rev4_Fabrication_Requirements.md` | `ff834604a7881e607b7f3738b32a202bc4a79a0c303cd1fa96c65d0d7a78321a` | package Rev4_Fabrication_Requirements.md | MANIFEST MATCH |
| `Gerbers/Board_Outline/ESP32_24V_Fan_Controller_Rev4-Edge_Cuts.gm1` | `6099db1003525fb071aec5962631e9455a596de83acc52b33301335d46a422a7` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-Edge_Cuts.gm1 | MANIFEST MATCH |
| `Gerbers/Copper/ESP32_24V_Fan_Controller_Rev4-B_Cu.gbl` | `d22530a9f512540e7b67246c41020f0b9b3766c37c522a0aebd64e6488e9fd8d` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-B_Cu.gbl | MANIFEST MATCH |
| `Gerbers/Copper/ESP32_24V_Fan_Controller_Rev4-F_Cu.gtl` | `aeeec7255e950044522c76acba814165a24b06c6bee7c0258da434bb9311c0f1` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-F_Cu.gtl | MANIFEST MATCH |
| `Gerbers/Drill_Files/ESP32_24V_Fan_Controller_Rev4-NPTH-drl_map.pdf` | `4b0d864f893f3e156554109d0cbd125d0c8f248dda918f2949e809ac12f9ddc1` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-NPTH-drl_map.pdf | MANIFEST MATCH |
| `Gerbers/Drill_Files/ESP32_24V_Fan_Controller_Rev4-NPTH.drl` | `770e3c6d680bfdc3cb07421d965c43b826409b67e20fc60eaf8e702ae4222585` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-NPTH.drl | MANIFEST MATCH |
| `Gerbers/Drill_Files/ESP32_24V_Fan_Controller_Rev4-PTH-drl_map.pdf` | `a45c52bf35e1d4feff03d5af17a1637fc5a3f5203c100b5b1d7d73e2c70bd6cc` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-PTH-drl_map.pdf | MANIFEST MATCH |
| `Gerbers/Drill_Files/ESP32_24V_Fan_Controller_Rev4-PTH.drl` | `a2b87638e849e974a466ce36da3df085ecc5906628b254e68264ea74f924efa8` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-PTH.drl | MANIFEST MATCH |
| `Gerbers/ESP32_24V_Fan_Controller_Rev4-job.gbrjob` | `d903fb16a98f685f30be84003a9a08818c44a5094185222275d32b21564c184b` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-job.gbrjob | MANIFEST MATCH |
| `Gerbers/ESP32_24V_Fan_Controller_Rev4_Gerber_Drill_v2.zip` | `1b128a68d126ed1eccbdba65c0d6c2e2c48e9a0a537d917d3c55b38c77144148` | archive of the 12 package Gerber/drill/job files | CONTENTS IDENTICAL |
| `Gerbers/Package_v2_GENERATED_FROM.txt` | `f79f7f1277dc682579f7b329739dfe364b734affaf9213c538718505abacc055` | package GENERATED_FROM.txt | IDENTICAL |
| `Gerbers/Package_v2_MANIFEST.sha256` | `9118df0a299fcc04a666297e689a278bd8c5d4b5e602fd15f04a332b526fa1a4` | package MANIFEST.sha256 | IDENTICAL |
| `Gerbers/Silkscreen/ESP32_24V_Fan_Controller_Rev4-B_Silkscreen.gbo` | `a7c5b060bce023695d841350aee74b80e9b1c9d4e8d660c017bd734d5ffe5acf` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-B_Silkscreen.gbo | MANIFEST MATCH |
| `Gerbers/Silkscreen/ESP32_24V_Fan_Controller_Rev4-F_Silkscreen.gto` | `04a802dbbda0603265eb012d77126e4c50f2658c4dd78b9e1833985eb26c68eb` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-F_Silkscreen.gto | MANIFEST MATCH |
| `Gerbers/Solder_Mask/ESP32_24V_Fan_Controller_Rev4-B_Mask.gbs` | `b1e1a7b6d56f131ec0581280e10ba3c86be6ffdddc647dfd1b3bc8e555b2efe9` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-B_Mask.gbs | MANIFEST MATCH |
| `Gerbers/Solder_Mask/ESP32_24V_Fan_Controller_Rev4-F_Mask.gts` | `83efd9e6704c22630c211f23a1a2de04a56aeace64896ad9f1ecc3b04645126e` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-F_Mask.gts | MANIFEST MATCH |
| `Gerbers/Solder_Paste/ESP32_24V_Fan_Controller_Rev4-B_Paste.gbp` | `b5125af4f52210052687df1a429cd6dfd7b67279d5ca5e50fa4777ab0ebfd66c` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-B_Paste.gbp | MANIFEST MATCH |
| `Gerbers/Solder_Paste/ESP32_24V_Fan_Controller_Rev4-F_Paste.gtp` | `60d0c0cf3a9ab8a650dc33857986f420b954e3785241cd853905899ec56fd5fe` | package 04_gerbers_drill/ESP32_24V_Fan_Controller_Rev4-F_Paste.gtp | MANIFEST MATCH |

## 4. Addendum 2026-11-29 — package v2.1 (design credit on the front silkscreen)
Sections 1–3 above describe the v2 copy and are kept unchanged as the record of that verification. For the board and the front-silkscreen Gerber, the values below supersede them.

**Change:** one `gr_text` "DESIGNED BY KACEM BEN MESSAOUD" on F.SilkS at (168.8, 171.8) mm, KiCad stroke font 1.0 mm, stroke 0.15 mm. The board file gains 11 lines and loses none. No copper, routing, zone, footprint, component, schematic, BOM or pick-and-place change. D8 remains onsemi MUR220G (schematic, PCB value MUR220, both BOMs).

**Placement:** chosen by an automated scan for a free area with ≥ 0.5 mm clearance to every front silkscreen, mask, pad, courtyard and footprint graphic, and ≥ 1.0 mm to the board edge. It was then checked on a 3D top render: no overlap with components, pads, mounting holes or existing labels.

| # | Check | Result |
|---|---|---|
| 12 | DRC on the v2.1 board (`--severity-all --schematic-parity`) | **PASS:** 0 violations, 0 unconnected items, 0 parity issues |
| 13 | Re-export of all 12 Gerber/drill/job files from the v2.1 board, same options as the package script | **PASS:** 11 files identical to v2 apart from creation-date lines; only `F_Silkscreen.gto` differs |
| 14 | Diff of the new `F_Silkscreen.gto` against v2 | **PASS:** 464 lines added, all within x 155.06–182.59 mm, y 171.25–172.25 mm; nothing removed except the two date lines |
| 15 | Unchanged files kept byte-identical | **PASS:** the 9 other Gerber/job files, PTH/NPTH `.drl` and both drill maps match `Package_v2_MANIFEST.sha256` |
| 16 | Ordering archive `…_Gerber_Drill_v2.1.zip` | **PASS:** 12 members, each byte-identical to the loose file in `Gerbers/` |

**New hashes:**
- Board: `f7a706867ee72e2ebd60052380d05802d23b63fce98d2346999b14cd8aa03c94`.
- `F_Silkscreen.gto`: `707ef81df7dceb97c564dfef4110fc09d82bb3f6474d4a9f9c6e7e945645f3c9`.
- Archive: `9d5b43d2ced7a44405601c7590571d36f09c6230823db415255408e4357c08b8`.
- Full provenance: `Gerbers/Package_v2.1_GENERATED_FROM.txt`.

**Not regenerated:** `Documentation/ESP32_24V_Fan_Controller_Rev4_PCB_layers.pdf` and `Assembly/Assembly_Drawings/Rev4_assembly_top_silk_fab.pdf` are still the v2 plots and do not show the credit text.

**Firmware added:** `Firmware/` and `Test_Reports/Firmware/` are byte-identical copies of the verified firmware sources, tests and records. The host tests were re-run from this location: 43 + 28 + 13 = 84 checks, 0 failures.

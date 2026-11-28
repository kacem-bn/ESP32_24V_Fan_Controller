# Rev 4 assembly notes (REVIEW ONLY, NOT RELEASED), 2026-11-28, v2 (final review)

**Base:** the Rev 3 notes (v3/v4 package) still apply. Rev 4 changes are marked **[Rev 4]**.

**Drawings:**
- `Rev4_assembly_top_fab.pdf`: the DNP part (**R6**) is crossed out.
- `Rev4_assembly_top_silk_fab.pdf`
- `Rev4_assembly_bottom.pdf`: no bottom parts.

**Placement files:**
- `../06_pick_and_place/Rev4_pos_SMD_top.csv`: 13 SMT parts (C4 C5 C6 D7 D9 F1 Q1 R9 R10 R11 R12 U2 U4).
- `Rev4_pos_all_fitted.csv`: 33 fitted parts. R6 is excluded.

**BOMs:**
- `../03_bom/Rev4_BOM_assembly_fitted_only.csv`: the assembly BOM. **R6 is not in it.**
- `Rev4_BOM_review.csv`: all parts, with a DNP column.

## Order of work
1. **SMT reflow, top side only:**
   - U2 SHT40, F1, Q1, D7 SMBJ30CA (bidirectional, no band);
   - **[Rev 4]** U4 TPS26600PWPR: pin-1 dot at the corner marked on the silkscreen, PowerPAD fully soldered, MSL 2;
   - D9 MBRS1100T3G: **band (cathode) toward U4 / FAN_POS**;
   - R9 5.36 k, R10 10.0 k, R11 232 k, R12 10.0 k (0.1 %);
   - **C4 Vishay VJ1210Y474KXBAT (470 nF 100 V, 1210)**, C5 VJ1206Y274KXBAT (270 nF 100 V, 1206), C6 VJ0603Y473KXAAC (47 nF 50 V, 0603).
   - Follow the SHT40 rules in the Rev 3 notes (no wash; U2 in the last reflow).
2. **THT:**
   - **[Rev 4] D5 = onsemi MUR120G; D8 = onsemi MUR220G** (2 A; final review). D6 = onsemi 1N5819G (Schottky). Same DO-41 body: **check the marking (MUR120 / MUR220 / 1N5819) at insertion; do not swap them**. Band = K = pad 1 (square).
   - D1 1N4148. R1, R2, R4, R5, R7, R8. C1 to C3. J4, JP1, U3, K1, J1, J2, DevKit sockets: as in Rev 3.
3. **[Rev 4] Do NOT fit R6.** R6 is a bypass for diagnosis only. Fitting it shorts D8 and U4 and removes the reverse, overvoltage and current-limit protection of the fan. The silkscreen says "R6 DNP - FITTING R6 DEFEATS FAN PROTECTION".

## [Rev 4] After assembly, before power
Measure TP13 (EF_RTN) to TP7 (RTN_24V) unpowered: it must not be a short. **EF_RTN must never be joined to RTN_24V or GND** (TI: doing so destroys U4 under reverse input).

TP9 is FAN_SW, TP10 the protected fan output, TP11 FLT (open drain), TP12 IMON, TP13 EF_RTN, TP14 +24V_FUSED.

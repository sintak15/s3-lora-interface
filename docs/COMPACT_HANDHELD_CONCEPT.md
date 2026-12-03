# Compact handheld concept with hidden Heltec

The [complete Fit1 front/rear/pocket print set](COMPACT_HANDHELD_FIT1.md) now
implements this concept. Use that guide for current print files and mounting
details. The earlier interactive drawing was an envelope-only study.

The replacement Heltec is the same V3.2 hardware with its broken OLED removed.
It can be hidden behind the CYD, eliminating the second display window. The
concept conservatively keeps the full measured 15.3 mm Heltec envelope,
including soldered pins; no thickness reduction is assumed from OLED removal.

The proposed body is **84 x 130 x 38 mm**, compared with the current
104 x 124 x 32 mm body. It is 20 mm narrower and 6 mm taller/deeper. Its plan
area decreases about 15%. A shallower upper power pocket keeps maximum depth
at **51.5 mm**, with 13.5 mm projection instead of 19.5 mm. These are packing
targets implemented in the Fit1 CAD/STLs; physical fit remains unverified.

The CYD is centered across the front. The battery, hidden Heltec, speaker and
MAX sit behind it. GPS occupies the upper front. The switch moves into the
top wall of the main body, away from the power PCB, so its clearance no longer
sets pocket projection. The external Heltec antenna uses a top bulkhead mount.
The lower rear speaker has a clear route to its grille below the power pocket.

## Proposed component coordinates

X starts at the left side, Y at the antenna end, Z at the outside front face.
All values are millimetres. Boxes include measured component envelopes where
available, but not unmeasured wires, mounting clips, screw heads or cable bends.

| Component | X, Y, Z | X/Y/Z envelope | Basis |
| --- | --- | --- | --- |
| CYD | 17, 35, 2.7 | 50 x 86 x 9.5 | Existing measured envelope |
| GPS antenna | 46, 8, 5.4 | 25 x 25 x 8 | 4 mm ceramic assumed; 8 mm assembly allowance |
| Hidden Heltec | 9.5, 44, 14 | 25.7 x 52 x 15.3 | Full prior measured envelope retained |
| Battery holder | 57.2, 43.4, 14.2 | 22.6 x 76.4 x 20.9 | Existing measured holder |
| Speaker | 11, 98, 18 | 40.8 x 28.2 x 10.3 | Existing measured housing |
| MAX17048 | 11, 16, 16 | 20.4 x 25.45 x 11.35 | Existing breakout envelope |
| GPS receiver | 37.6, 47, 18 | 18 x 18 x 8 | Provisional ATGM336H envelope; moved below pocket |
| Power assembly | 7, 12, 29.9 | 70 x 30 x 15 | User-confirmed envelope |
| SMA / cable-exit reserve | 62, 4.2, 17 | 9 x 12 x 10 | Provisional; behind reinforced panel |
| Toggle body reserve | 12, 2.4, 9 | 18 x 12 x 14 | Provisional body; measured opening 14 x 8.55 |

Four 8 mm corner-post envelopes centered at (5,5), (79,5), (5,125), (79,125)
were checked with these boxes: no volumetric intersections. Main component
envelopes stay inside the nominal shell, including its 1.6 mm rear skin. This
does not establish mounting feasibility or validate wiring/connector access.

The battery has a nominal 2 mm depth gap behind the CYD and 1.3 mm to the
inside rear surface. The hidden Heltec has 1.8 mm separation from the CYD;
its rear clearance is 7.1 mm. These close stacks need real fit checking.

## Power pocket and charger access

The compact concept keeps the 74 x 34 mm cavity, 70 x 30 x 15 mm power
assembly and 5 mm tall / 5 mm wide end ledges (Fit2 extends the original
3 mm projection by another 2 mm). At 51.5 mm overall depth,
the floor is at Z=49.9 and PCB support plane at Z=44.9. The component envelope
extends forward to Z=29.9, 8.1 mm into the main body, behind the upper modules.
Fit1 adds three pocket fasteners, the shell alignment lip and matching USB
cable relief, with CAD assembly checks described in the print guide.

The charger gets an 18 mm wide full U-slot down to the floor. A separate
[fit11 pocket for the current back plate](POWER_POCKET_FIT2.md) is exported;
it retains the existing switch slot and 19.5 mm projection. It is not the
shallower compact Fit1 pocket. Use the three matched compact files together.

The 25.6 mm antenna seat allows 0.3 mm per side around the assumed ceramic.
The full antenna backing PCB/feed, ground-plane requirements, sky-facing
orientation and radio/power noise performance remain to be checked. No new
mounting measurements, RF improvements or weather sealing are established.

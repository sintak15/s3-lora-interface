# Fit21 narrow battery, MAX and power-board pocket

Fit21 is a separate **66 x 112 x 25.5 mm pocket concept**. It turns the intact
power board and existing single-18650 holder lengthwise, side by side. The MAX
unit occupies the space above the power board, and the switch sits above the
holder. Four internal corner posts eliminate the previous external mounting
ears. The battery holder remains directly on the floor, with no support ledges
under it. Components are not stacked on one another.

The original pocket and Fit20 front/back/source files are preserved. This
pocket **does not fit their mounting pattern**. A matching main back and the
narrower case internals have not been generated. The dashed 76 x 124 mm case
outline in the plan is a packaging target, not a validated enclosure.

![Dimensioned pocket plan](images/slim-pocket-fit21-plan.svg)

## Size comparison

| Dimension | Existing Fit18, including mounts | Fit21 concept |
| --- | ---: | ---: |
| Width | 89.3 mm | **66 mm** |
| Length | 92.8 mm | **112 mm** |
| Projection | 25.5 mm | **25.5 mm** |
| Modeled solid volume | 31,824.7 mm3 | 32,360.1 mm3 |

Overall width decreases **26.1%**, while length increases 19.2 mm. There are
no mounting ears beyond the stated 66 x 112 mm footprint. The concept leaves
5-7 mm per side within a proposed 76-80 mm main body. The full case needs its
own layout and clearance checks, including the CYD, Heltec, GPS and speaker.
The main-case height target remains 124 mm. Solid volume is about 1.7% higher
at this stage; filament use and print time have not been compared in a slicer.

## Layout and retained hardware

Coordinates are pocket-local: X across, +Y toward the top, Z from the exterior
rear floor toward the open mating rim. Print the floor at Z=0 as supplied.

| Item | X, Y, Z (mm) | X/Y/Z reserve (mm) |
| --- | --- | --- |
| Intact power board | 4.2, 9, 6.6 | 30 x 70 x 15 |
| Existing 18650 holder | 39.2, 9, 1.6 | 22.6 x 76.4 x 20.9 |
| MAX unit | 8.2, 84, 4.4 | 25.45 x 20.4 x 11.35 |
| Switch body/wiring reserve | 51.6, 86.5, 11.5 | 12 x 18 x 14 |

The holder and power-board bays have a **5 mm gap** between their module
envelopes. The PCB has two **5 mm-high end ledges**, spanning 34 mm across its
30 mm width, with **3 mm bearing** under each end. Neither ledge extends under
the holder. Low guides locate the holder; final retention and wire routing
remain to be checked. Mating-rim clearance is 3 mm above the holder, 3.9 mm
above the power assembly and 9.75 mm above the MAX envelope.

The MAX uses the earlier confirmed four support centres, rotated with the
module: **20.45 x 15.4 mm pitch**, 4.2 mm-diameter posts, a 4.4 mm seat and
**1.6 mm pilots, 3.2 mm deep**. M2 x 4 mm screws retain the previous nominal
engagement through a 1.6 mm PCB. Confirm the current board and connector exits.

Charging USB is on the **left long wall near the bottom**, retaining a
**13 x 12.9 mm U-slot** open at the mating rim. Its centre is 19.6 mm from the
bottom. The assumed connector position rotates the prior board-to-port
relationship by 90 degrees; verify it on the real board before printing.
The modeled external plug/boot approach is 20 x 30 x 14 mm.

The switch retains its **14.3 x 8.85 mm opening**, now on the right wall above
the holder. Its body reserve clears the holder by only **1.1 mm** and the top
corner post by **0.5 mm**. Check the real switch, terminals and wire bends in
this area; the older body reserve is provisional.

The pocket has four **2.5 mm pilots, 8 mm deep** at X=3.5/62.5,
Y=3.5/108.5 mm. A future matching back should have 3.2 mm clearance holes.
Posts retain the earlier open floor relief and tapered blind end to reduce
material. The floor is 1.6 mm; nominal walls are 2.4 mm with selected panels
relieved to 1.6 mm. Mount roots and port surrounds retain full thickness.

## Files and checks

- [Pocket concept STL](../hardware/enclosure/slim-power-pocket-fit21.stl)
- [Editable OpenSCAD model](../hardware/enclosure/enclosure_slim_power_pocket_fit21.scad)
- [Geometry report](../hardware/enclosure/slim-power-pocket-fit21.json)
- [Dimensioned plan](images/slim-pocket-fit21-plan.svg)

Regenerate with `python tools/export_slim_pocket_fit21.py`. The exporter checks
one closed, consistently wound solid on the bed, no modeled component/plastic
intersection, open screw bores and USB approach clearance, using a 0.02 mm
contact tolerance. It verifies hashes of the preserved Fit18 and Fit20 files.
These checks do not establish physical fit, retention, wire clearance or full
main-case compatibility. This is a review/bench-fit prototype, not a matched
replacement set for the existing case.

![Component envelopes in the pocket](images/slim-pocket-fit21-layout.png)

![Pocket supports without components](images/slim-pocket-fit21-empty.png)

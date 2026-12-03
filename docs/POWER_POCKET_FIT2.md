# Power pocket: first physical fit revision

## Back-plate pocket-hole pattern rotated 180 degrees (fit19, current back)

- [Revised back STL](../hardware/enclosure/rear-power-pocket-fit19-main.stl)
- [Back geometry report](../hardware/enclosure/rear-power-pocket-fit19-main.json)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit19_rotated_back.scad)
- [Existing pocket STL, unchanged](../hardware/enclosure/rear-power-pocket-fit18-battery.stl)

Only the back-plate pocket mounting pattern changes. Its four 3.2 mm clearance
holes and reinforcing pads rotate 180 degrees in XY about the pocket opening
centre, **X=52, Y=72 mm**. The 104 x 124 mm case outline, case screw holes,
pocket opening and lightweight wall recesses retain their previous geometry.

| Previous back hole X,Y (mm) | Rotated back hole X,Y (mm) |
| --- | --- |
| 14.6, 28.6 | 89.4, 115.4 |
| 95.4, 28.6 | 8.6, 115.4 |
| 21.6, 114.4 | 82.4, 29.6 |
| 82.4, 114.4 | 21.6, 29.6 |

The previous holes are filled and their old pads are removed. The new pads
remain joined to the back plate; no middle mounting bridge is added.
The Fit18 pocket STL is not modified or re-exported. Assembly checks place
that existing pocket in the requested opposite orientation (180 degrees
around the opening centre); the hole pattern does not match the previous
pocket orientation. Review the port orientation before fastening the parts.

The back exports with its exterior flat face on the bed. Checks verify one
closed solid, new holes open, previous holes filled, and no modeled part,
hardware or USB approach intersection in the rotated assembly. Physical fit
and strength remain unverified. Regenerate with `python tools/export_rotated_back.py`.

![Fit19 back with rotated pocket clearance holes](images/power-pocket-fit19-back.png)


## Lighter walls (fit18)

- [Lighter pocket STL](../hardware/enclosure/rear-power-pocket-fit18-battery.stl)
- [Lighter main back STL](../hardware/enclosure/rear-power-pocket-fit18-main.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit18_lightweight.scad)
- [Pocket geometry report](../hardware/enclosure/rear-power-pocket-fit18-battery.json)
- [Back geometry report](../hardware/enclosure/rear-power-pocket-fit18-main.json)

Fit18 retains the Fit17 exterior dimensions and mating geometry. The screw
positions and 2.5 mm pocket pilots / 3.2 mm back clearance holes match Fit17.
The board supports remain 8 x 34 x 5 mm with 3 mm end bearing; the holder rests
on the floor. USB, switch, holder and wiring reserves are unchanged. Fit17 and
Fit18 pocket/back parts can be mixed; print each part separately, flat face down.

Broad wall sections have shallow interior recesses reducing their thickness
from 2.4 to 1.6 mm. The 1.6 mm floors remain intact. Full wall thickness remains
around posts, corners, ports, mating rims, ledges and wall roots. The recesses
have 0.8 mm tapered returns to avoid introducing flat overhangs. The thinner
wall panels are more flexible; impact strength has not been physically tested.

| Part | Fit17 solid volume (mm3) | Fit18 solid volume (mm3) | Reduction |
| --- | ---: | ---: | ---: |
| Main back | 28390.7 | 26244.1 | 7.56% |
| Pocket | 33720.5 | 31824.7 | 5.62% |

The pair uses **6.51% less modeled solid volume**. This is a geometry
comparison, not measured filament consumption or a verified print-time saving.
Both parts pass closed-solid, bed-contact and modeled component, mating and
USB cable approach checks. Physical fit and strength remain unverified.

The user's current profile is a 0.4 mm nozzle, 0.32 mm layers, three walls and
20% infill. Compare Fit17 and Fit18 with identical settings first. Keep the
three walls; optionally compare 10% infill afterward, since the thick regions
may benefit but the thin walls/floors will still be dominated by shells.
Perimeters are a major contributor to strength; local modifiers can preserve
extra material around screws without increasing it everywhere. See
[Prusa's layers/perimeters guidance](https://help.prusa3d.com/article/layers-and-perimeters_1748)
and [local modifiers](https://help.prusa3d.com/article/modifiers_1767).

Regenerate Fit18 with `python tools/export_battery_pocket.py`.

![Lighter Fit18 pocket layout](images/power-pocket-fit18-layout.png)


## Corner mounts and M3-sized screw pilots (fit17)

Print this matched pair for the existing 104 x 124 mm enclosure:

- [Replacement main back STL](../hardware/enclosure/rear-power-pocket-fit17-main.stl)
- [Enlarged pocket STL](../hardware/enclosure/rear-power-pocket-fit17-battery.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit17_corner_posts.scad)
- [Back geometry report](../hardware/enclosure/rear-power-pocket-fit17-main.json)
- [Pocket geometry report](../hardware/enclosure/rear-power-pocket-fit17-battery.json)

Viewed with the USB opening at the bottom, the 18650 holder sits above the
power board with their long edges parallel. They occupy separate rows in the
same pocket, with no stacking in depth. The holder rests directly on the floor.
Only the board has ledges: **8 mm wide, 34 mm long and 5 mm high**. The ledges
stop before the battery area. Widening the cavity gives the centered 70 mm PCB
3 mm of nominal end bearing on each ledge; confirm clear PCB margins.

Fit15 added 2 mm to the cavity width, symmetrically about the original centre.
The 76.4 mm holder now has 1.8 mm clearance at each end, up from 0.8 mm.
The ledges grow from 7 to 8 mm inward so the 70 mm board retains 3 mm of
bearing at each end. Ledge projection is calculated from cavity width and
target board bearing; source assertions check both ends. Board and USB X
positions remain unchanged; the switch follows the widened right wall.

The holder reserve is **76.4 x 22.6 x 20.9 mm**, taken from the project's existing
holder envelope. Confirm the actual holder, terminals and wire exits before
printing. This is space for a holder, not a new cell-contact assembly.

The pocket has an 80 x 76 mm cavity and projects 25.5 mm from the 32 mm main
body, giving a maximum assembled depth of **57.5 mm**. The exterior pocket body
is 84.8 x 80.8 mm, excluding its mounting ears. Its 1.6 mm floor remains.
The power-board and holder envelopes clear the back plane by 3.9 and 3 mm,
respectively. Routing/connector clearances still need physical checking.

The USB opening is a **13 mm-wide U-slot, 12.9 mm deep from the mating
rim**. Its upper bridge is removed. The lower wall above the interior floor
increases from 5 to **11 mm**, adding the requested **6 mm**. The 1.6 mm floor
remains intact. The slot is 5 mm narrower than Fit15 (2.5 mm filled on each side), with its
centre along the wall unchanged.

The **14.3 x 8.85 mm switch cutout** remains on the right/high-X wall between
the board and holder. Its internal reserve remains 12 x 18 x 14 mm.

The pocket now has four corner mounts. The upper two stay at X=21.6/82.4,
Y=114.4 mm. The new lower two are at **X=14.6/95.4, Y=28.6 mm**, matching the
marked lower corners. The right lower post is slightly outboard of the pocket
corner to preserve USB access. The middle-left mounting post and its bridge
across the back opening are removed, along with the bottom-centre post/hole.

All four pocket posts have **2.5 mm nominal pilot holes**, 8 mm deep. The matching
back has **3.2 mm pass-through holes** for M3-sized screws. These are separate
pilot and clearance functions: check printed fit or tap the post holes as
appropriate for the actual screw and material. The four main-case screw holes
remain unchanged. Print both Fit17 pieces; earlier back hole patterns do not
match the relocated lower posts.

Both STLs are separate files, oriented with exterior flat faces on the bed.
The USB slot remains open at the rim. No combined print plate is provided.
The right lower post leaves 9 mm horizontally to the edge of the 13 mm USB
slot and 0.5 mm to the modeled 30 mm-wide external boot approach. Its joining
rib also clears that approach in the boolean check. The approach reserve is
30 x 20 x 14 mm; confirm the actual cable's boot and bend clearance.

Mesh checks verify one closed solid per part and no modeled hardware, shell or
USB approach intersection, using a 0.02 mm check tolerance. Physical fit is not yet verified.
Fit17 source and exports are retained as the full-wall version.

![Fit17 layout: blue holder above green power board, brown switch reserve on right](images/power-pocket-fit17-layout.png)


## Open USB rim with middle mounts (fit16)

- [Previous pocket](../hardware/enclosure/rear-power-pocket-fit16-battery.stl)
- [Previous main back](../hardware/enclosure/rear-power-pocket-fit16-main.stl)
- [Previous source](../hardware/enclosure/enclosure_rear_power_pocket_fit16_usb_open_rim.scad)

Fit16 has the same USB slot and board/holder layout, with middle-left and
bottom-centre mounting points. Fit17 replaces these with lower corner posts.

## Enclosed USB window and wider holder clearance (fit15)

- [Previous pocket](../hardware/enclosure/rear-power-pocket-fit15-battery.stl)
- [Compatible main back](../hardware/enclosure/rear-power-pocket-fit15-main.stl)
- [Previous source](../hardware/enclosure/enclosure_rear_power_pocket_fit15_battery_clearance.scad)

Fit15 has an 18 x 9.9 mm enclosed USB window, 9 mm upper fill and 5 mm lower
fill. Fit16 removes the upper bridge and adds 6 mm to the lower fill.

## First board/holder layout (fit14)

- [Previous main back](../hardware/enclosure/rear-power-pocket-fit14-main.stl)
- [Previous pocket](../hardware/enclosure/rear-power-pocket-fit14-battery.stl)
- [Previous source](../hardware/enclosure/enclosure_rear_power_pocket_fit14_battery.scad)

Fit14 has a 78 x 76 mm cavity, 7 mm ledge projection and 0.8 mm holder end
clearance. Fit15 widens the matched back/pocket pair and preserves PCB bearing.

## Enclosed USB-C window (fit13)

- [Pocket STL](../hardware/enclosure/rear-power-pocket-fit13-usb-window.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit13_usb_window.scad)
- [Geometry report](../hardware/enclosure/rear-power-pocket-fit13-usb-window.json)

The USB opening has 3 mm of wall added at the mating-rim end and 5 mm above
the interior floor, leaving an 18 x 9.9 mm rectangular window. These fill the
two marked regions in the reference screenshot. The original 1.6 mm floor,
8 mm-wide / 5 mm-high PCB ledges, switch cutout and three screw locations remain.
The opening stays at its existing position along the long wall. Check cable
clearance in the physical part; the enclosed window introduces a printed bridge.


## 8 mm ledges with switch cutout (fit12)

- [Pocket STL](../hardware/enclosure/rear-power-pocket-fit12-8mm-ledges.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit12_8mm_ledges.scad)
- [Geometry report](../hardware/enclosure/rear-power-pocket-fit12-8mm-ledges.json)

Based on the existing-case fit11 pocket. Both PCB ledges now project 8 mm
inward and remain 5 mm high. The original 14.3 x 8.85 mm switch cutout,
18 mm full-height USB U-slot, three screws and backplate interface are retained.
Only this pocket needs reprinting. The compact-case pocket is a different part;
its switch opening is in the main body.


## Full-height USB U-slot (fit11)

- [Pocket STL](../hardware/enclosure/rear-power-pocket-fit11-full-usb-u.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit11_full_usb_u.scad)
- [Geometry report](../hardware/enclosure/rear-power-pocket-fit11-full-usb-u.json)

The charger opening is now an 18 mm wide U-slot open from the mating rim all
the way to the interior floor, 17.9 mm deep. It removes the fixed vertical
alignment of the oval opening reported too low during fitting. The 1.6 mm
floor remains intact; there is no bridge above the opening to support.

Its position along the same long wall remains 15 mm from the high-X outside
short wall. The three screw locations, 74 x 34 mm cavity, 19.5 mm projection,
switch slot and 5 x 3 mm PCB ledges match fit10. It is intended for the current
main back plate; maximum assembled depth stays 51.5 mm. Mesh checks confirm
one connected, closed solid. Physical cable access and wall rigidity still
need a fit check. The main back plate closes the top of the U when assembled.

This export fits the existing 104 x 124 mm / 32 mm-body design. It is separate
from the proposed [compact hidden-Heltec layout](COMPACT_HANDHELD_CONCEPT.md),
which now has its own [matched Fit1 print set](COMPACT_HANDHELD_FIT1.md).

## Switch clearance: pocket 2 mm taller (fit10)

- [Updated pocket STL](../hardware/enclosure/rear-power-pocket-fit10-height-plus2.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit10_height_plus2.scad)

The pocket projection increases from 17.5 to 19.5 mm, making maximum assembled
depth 51.5 mm while retaining the 32 mm main body. The switch slot stays
14.3 mm wide and 8.85 mm deep from the mating rim. Consequently its bottom
sits 2 mm higher relative to the interior floor and PCB supports: 9.05 mm
above the floor rather than 7.05 mm. It is not deepened or enlarged.

Both PCB ledges remain 5 mm above the floor. The oval USB opening follows
the floor-mounted board by moving 2 mm farther from the mating rim (centre
now 11.5 mm from the rim). Screw positions and the existing back-plate
interface are unchanged. One-piece closed-mesh checks passed; physical
switch/board clearance still requires trial fitting.

## PCB end ledges (fit9)

- [Pocket STL with PCB end supports](../hardware/enclosure/rear-power-pocket-fit9-pcb-ledges.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit9_pcb_ledges.scad)

Two integral ledges support the short ends of the PCB. Each rises 5 mm above
the interior floor, extends 3 mm into the cavity from its short end wall, and
spans the full 34 mm between the long walls. They join the existing floor and
walls and print upward from the floor in the supplied orientation. The support
tops are 6.6 mm above the print bed, including the 1.6 mm floor. The clear span
between ledges is 68 mm. No changes were made to USB/switch openings, exterior
dimensions or the three-screw back-plate interface. Check PCB end margins,
solder tails and component clearance on the next physical fit. Mesh checks
passed.

## Toggle-switch U-slot (fit8)

- [Pocket STL with switch slot](../hardware/enclosure/rear-power-pocket-fit8-switch.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit8_switch.scad)

The screenshot-marked low-X short wall receives a U-shaped slot open at the
mating rim, toward the +Y corner. The measured switch is 14 x 8.55 mm;
the opening is 14.3 mm wide x 8.85 mm deep, allowing 0.15 mm per side.
Slot centre is Y=102 mm. The opposite-end oval USB opening, three screw
positions and back-plate interface are unchanged. Physical switch retention,
flange overlap, terminal clearance and board clearance require trial fitting;
the given dimensions do not establish those features. Mesh checks passed.

## Opposite-end oval USB-C access (fit7)

- [Revised pocket STL](../hardware/enclosure/rear-power-pocket-fit7-usbc-opposite.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit7_usb_opposite.scad)

The opening moves to the opposite end of the same -Y long wall, centred
15 mm from the high-X exterior short wall (X=76.4 mm). Its 18 x 12 mm size
and 9.5 mm height from the mating rim are unchanged. The omitted screw post
also moves to the high-X / low-Y corner to clear the plug; the old omitted
low-X post is restored. Three original back-plate holes are used, leaving the
hole nearest the new opening unused. No back-plate reprint is required.
The revised STL passed closed-mesh checks.

## Enclosed oval USB-C access (fit6)

- [Oval-opening pocket STL](../hardware/enclosure/rear-power-pocket-fit6-usbc-oval.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit6_usb_oval.scad)

An 18 x 12 mm obround opening with semicircular ends replaces the U-shaped
notch. It is centred 15 mm from the exterior short wall and 9.5 mm from the
mating rim, retaining 3.5 mm of wall at the rim. The three-screw mounting and
74 x 34 mm cavity are unchanged, for use with the current main back plate.
The size is a generous allowance for larger USB-C housings, not a guarantee
for every cable; check the actual plug and recess depth. Unlike the open notch,
the enclosed window has overhangs and a short bridge: inspect the slicer preview
and use local support if necessary. Closed-mesh checks passed.

## Three-screw charger-clearance revision (fit4)

- [Three-screw pocket STL](../hardware/enclosure/rear-power-pocket-fit4-three-screws.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit4_three_screws.scad)

The low-X / low-Y screw post and its connecting rib are omitted because they
block the charger cable approach. The three remaining posts keep their original
locations. Use the existing back plate and leave its fourth hole unused; do not
install a screw into that hole. The 74 x 34 mm cavity, 18 x 15 mm open charger
notch and measured socket position are unchanged from fit3. Physical cable
clearance and three-screw rigidity still require a fit check.

## Measured charger revision (fit3)

- [Updated pocket STL](../hardware/enclosure/rear-power-pocket-fit3-charger.stl)
- [Updated source](../hardware/enclosure/enclosure_rear_power_pocket_fit3.scad)

User measurements place the USB-C socket centre 15 mm from the outside
charger-end short wall and approximately 9.5 mm from the mating rim.
The revised notch centre is X=27.6 mm in assembly coordinates. It remains
18 mm wide and now extends 15 mm from the mating rim, allowing 5.5 mm
beyond the measured socket centre. It is open at the rim for printing.
This is a generous access notch rather than a close-fitting socket hole;
plug housing dimensions remain unmeasured. The cavity, screw pattern and
compatibility provisions below remain unchanged. Earlier files are retained.

The supplied November 14 fit photos show a tight power assembly and a manually
cut charger opening. This revision grows the cavity by **2 mm total in each
plan dimension**, from 72 x 32 to 74 x 34 mm. Growth is centred, 1 mm per side.
The exterior grows from 76.8 x 36.8 to 78.8 x 38.8 mm, retaining 2.4 mm walls
and the lightweight 1.6 mm roof. Depth remains unchanged.

- [Revised pocket STL](../hardware/enclosure/rear-power-pocket-fit2-charger.stl)
- [Editable source](../hardware/enclosure/enclosure_rear_power_pocket_fit2.scad)
- [Compatible existing lightweight back plate](../hardware/enclosure/rear-power-pocket-light-main.stl)

## Existing back plate

The four screw centres and mating height are unchanged. The old tight collar
is removed rather than thinning it to approximately 0.5 mm or enlarging its
outside and requiring a new back plate. Existing screws now locate the cup.
The original plate opening is 75.6 x 35.6 mm overall, with rounded corners;
it is larger than the new cavity in each principal dimension. Existing corner
radii remain a local restriction at the plate plane. Confirm actual board
corners clear that opening before tightening. No back-plate reprint is intended.

## Charger opening

An 18 mm wide x 11 mm high notch opens from the pocket mating edge through
the long side near the charger end, matching the arrangement inferred from
the photos. It is on the -Y wall near the low-X end in assembly coordinates.
Its centre is X=27 mm, 10 mm from the reference board end. The notch is open
at the seam and avoids a printed lintel in the supplied flat-face-down
orientation. The mounting screw pilot remains outside the notch.

These opening dimensions and offsets are **photo-based allowances**, not
measured connector or cable-boot dimensions. Verify the opening against the
actual fitted assembly; adjust `charger_offset`, `charger_notch_width` and
`charger_notch_height` in the source if needed. The board can be reversed in
the cavity if the charger is at the opposite end.

OpenSCAD export passed and the STL is one closed mesh. Back-plate modules
and the screw pattern were compared with the previous lightweight model and
are unchanged. Physical fit, cable access and screw engagement require checking
on the new print. No shoes or firmware changes are included.

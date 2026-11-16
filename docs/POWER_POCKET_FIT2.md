# Power pocket: first physical fit revision

## Switch clearance: pocket 2 mm taller (fit10, current)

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

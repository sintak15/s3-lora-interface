# Rear power pocket and desk stand concept

The November 14 photos show the components positioned in the existing case,
with the separate charger/boost carrier needing additional space. The user
confirmed a 70 x 30 x 15 mm power assembly and selected **32 mm total main-body
depth**, superseding the earlier 25 mm trial. Top means the Heltec antenna and
power-switch end.

The [separate OpenSCAD concept](../hardware/enclosure/enclosure_rear_power_pocket_concept.scad)
uses the existing V4 104 x 124 mm outline and 16 mm front seam as references.
It does not replace the V4 or V6 print sets. The layout follows the photographed
portrait case, rather than the unassembled landscape V6 proposal.

| Feature | Starting dimension |
| --- | --- |
| Main body, outside front to outside rear | 32 mm |
| Power assembly envelope | 70 x 30 x 15 mm |
| Rear pocket exterior footprint | 76.8 x 36.8 mm |
| Pocket projection beyond main rear | 17.5 mm |
| Maximum front-to-rear thickness | 49.5 mm |
| Shell wall and rear skin | 2.4 mm |
| Lower desk feet | 1 mm projection |
| Nominal screen inclination from desk | About 13 degrees |

The pocket is across the upper rear, inset from the antenna/switch end. Its
continuous interior opens into the main enclosure. Board clearance is 1 mm;
another 1.5 mm is reserved for retention. The green preview box represents the
complete assembly envelope, not a PCB support surface. Do not place retainers
against components or solder joints based on that box.

The downhill pocket edge and two lower feet form the desk contacts. The angle
is calculated from their height difference and spacing. It is a gentle desk
incline, not an upright stand. Rounded pocket corners soften the external step;
rubber contact pads could improve grip after physical testing.

## Fit-prototype limits

### Two-piece print variant

The [split OpenSCAD model](../hardware/enclosure/enclosure_rear_power_pocket_split.scad)
implements a flat-backed shell and separate pocket cup. Printable exports:

- [Both parts, oriented on one 190.8 x 124 mm layout](../hardware/enclosure/rear-power-pocket-split-layout.stl)
- [Main rear shell](../hardware/enclosure/rear-power-pocket-split-shell.stl)
- [Power-pocket cup](../hardware/enclosure/rear-power-pocket-split-cup.stl)

Print in the supplied orientation: flat exterior surfaces on the bed and open
cavities upward. Neither part has a large ceiling to support. The cup has four
full-height external screw bosses, a 3 mm locating collar and 0.3 mm nominal
clearance per side. Attach from inside the shell using four M2 screws through
2.3 mm clearance holes into 1.6 mm pilots. M2 x 8 mm is a trial starting length
through the 2.4 mm skin; verify engagement and tapping on a sample first.
No mounting screws or power-board retainers are included in the STL.

The split version omits integrated lower feet so the main rear can sit flat
on the print bed. Apply two 1 mm rubber pads near the lower end after printing.
External cup screw bosses slightly change its desk-contact geometry; expect
roughly a 12-13 degree incline, depending on pad position and compression.
The 32 mm body and 49.5 mm maximum assembled depth are retained. These are
fit prototypes; final ports, front mating lip and power-board retention remain
pending. Mesh checks passed; support-free printing has not been physically
verified on a particular printer or slicer profile.

This is a rear-volume and stand concept, not a finished replacement lid.
The 32 mm body must be checked against the real holder, wiring, connector bends
and front-mounted components. Existing front mounts have not been moved or
validated at this reduced depth. The pocket overlaps the upper component area
in plan view; separation in depth and antenna/switch hardware clearance must
be checked physically. Antenna performance requires a separate practical check.

Final board retention, mating lip, USB opening, antenna/switch openings and
speaker ventilation are intentionally pending measured positions. Blind corner
pilots are provisional. Existing case screws may be too long for the shallower
rear; measure engagement before assembly. Use the section preview to inspect
the hollow pocket. Prototype export has the seam on the bed and requires
support for the rear skin and pocket ceiling; print orientation and a possible
separate pocket cap remain manufacturing decisions.

No firmware, existing enclosure source, published STL, or remote repository
is changed by creating this separate concept.

# Enclosure files

All OpenSCAD sources, published STL exports, JSON geometry reports and fit
coupons live in this folder. Run tool commands from the repository root. Part
names and geometry are unchanged by the repository reorganization.

## Fit21 narrow pocket concept: battery, MAX and power board

- [66 x 112 x 25.5 mm pocket concept](slim-power-pocket-fit21.stl)
- [Editable model](enclosure_slim_power_pocket_fit21.scad)
- [Layout comparison, dimensions and limits](../../docs/SLIM_POWER_POCKET_FIT21.md)

The holder and intact power board run lengthwise, with the MAX and switch in
the upper bays. Four internal corner posts remove the wide mounting ears.
This separate prototype is 26.1% narrower overall than the current pocket.
It requires a new matching back; the 76-80 mm main-case width is still a layout
target. Existing Fit18 and Fit20 files are preserved.

## Fit20 handheld: centered, higher CYD; current pocket retained

- [New front](handheld-fit20-front.stl)
- [Matching back](handheld-fit20-back.stl)
- [Removable Heltec/GPS carrier](handheld-fit20-carrier.stl)
- [Reuse the unchanged current pocket](rear-power-pocket-fit18-battery.stl)
- [Editable source](enclosure_handheld_fit20_top_cyd.scad)
- [Layout, previews and fit limits](../../docs/HANDHELD_FIT20.md)

The main body stays 104 x 124 x 32 mm. The portrait CYD is centered across
the case and moves 13 mm higher, leaving about 32 mm below the screen opening.
The Heltec is internal with no display cutout. Pocket geometry, position and
latest Fit19 mounting orientation remain unchanged. Print the three new body
parts separately and reuse the pocket. Physical trial fitting remains necessary.

## Earlier compact handheld Fit1 prototype

- [Front shell](compact-handheld-fit1-front.stl)
- [Main rear shell](compact-handheld-fit1-rear.stl)
- [Fit3 shallow power pocket: extended ledges and full USB U-slot](compact-handheld-fit3-power-pocket.stl)
- [Source](enclosure_compact_hidden_heltec.scad)
- [Print settings, assembly, dimensions and fit limits](../../docs/COMPACT_HANDHELD_FIT1.md)

Print all three for the new 84 x 130 x 38 mm case; maximum depth is 51.5 mm.
The OLED-free Heltec is hidden behind the centered CYD. These are mesh-checked
first-fit prototypes with modeled mounting/case-clearance checks; they have
not been physically fitted. They do not mate with the older front/back/pocket.
Fit3 changes only the pocket ledges: 8 mm inward projection, 5 mm height.
The Fit1 front and rear still match; reprint only the pocket for this update.

## Existing case: Fit19 back and unchanged Fit18 pocket

- [Back plate: pocket-hole pattern rotated 180 degrees](rear-power-pocket-fit19-main.stl)
- [Existing lighter pocket, unchanged](rear-power-pocket-fit18-battery.stl)
- [Back source](enclosure_rear_power_pocket_fit19_rotated_back.scad)
- [Pocket source](enclosure_rear_power_pocket_fit18_lightweight.scad)
- [Dimensions, orientation, print notes and fit history](../../docs/POWER_POCKET_FIT2.md)

Fit19 rotates only the back-plate pocket mounting holes and pads, about the
opening centre X=52, Y=72 mm. Clearance holes remain 3.2 mm. The main case
outline, its screw holes and the aperture remain the 104 x 124 mm design.
The existing Fit18 pocket keeps its 2.5 mm post pilots, board ledges, holder
floor, USB/switch openings and four corner posts. Checks place that unchanged
pocket in the opposite orientation; review port orientation before assembly.
Print the back and pocket separately, with the supplied flat faces on the bed.

The [previous Fit18 back](rear-power-pocket-fit18-main.stl) remains available
for the previous pocket orientation. Fit18 recesses broad wall panels to
1.6 mm while retaining 1.6 mm floors and full material around mounts and ports.
Physical fit/strength and slicer time savings remain unverified. The separate
compact case above uses different parts.

## Earlier V6 landscape proposal

[Standalone OpenSCAD source](enclosure_v6_slim.scad) and
[dimensions, parts and measurement checklist](../../docs/ENCLOSURE_V6_SLIM.md).
112 Ãƒâ€” 108 Ãƒâ€” 32 mm; landscape CYD at the top, solid lower grip, internal Heltec
with four pins, horizontal single 18650
holder, 25 Ãƒâ€” 20 mm USB-C power board, 12 mm K-pad button and ATGM336H.
The auxiliary mount retains the earlier ADS1115 envelope; current MAX17048
breakout fit requires measurement.
Print the fit samples and measure provisional module envelopes before full shells.

## Sensor revision and existing-case adapters

The [sensor enclosure guide](../../docs/ENCLOSURE_SENSORS.md) contains new direct-mount shells and separate ATGM336H, antenna and ADS1115 retrofit parts for trying the current printed case. Dimensions are provisional; print the small fit parts first.

## Existing V4 print set

These mounts predate the ATGM336H/ADS1115 build. Use the adapters above and
verify fit; the older board dimensions do not specify the current modules.

| Part | Printable file | Notes |
| --- | --- | --- |
| Front face | [Tapered GPS supports](enclosure-v4-front-gps-tapered-rims.stl) | [GPS supports and 1.8 mm CYD pilots](../../docs/GPS_TAPERED_RIMS.md) |
| Base and two Heltec brackets | [Combined 180 mm plate](enclosure-v4-latest-base-and-heltec-brackets.stl) | [Base screw posts](../../docs/MAX_SCREW_POSTS.md) |
| Base alone | [Existing breakout screw-post base](enclosure-v4-base-max-screw-posts.stl) | Same base as the combined plate |
| Antenna retainers | [Matching brackets](enclosure-v4-antenna-rails-repair.stl) | [GPS repair and matching rails](../../docs/GPS_PHOTO_REPAIR.md) |
| Speaker retainer | [Frame](enclosure-v4-speaker-frame.stl) | [Remaining printed parts](../../docs/REMAINING_PRINTED_PARTS.md) |

Print at 100% scale in millimetres with the supplied bed orientation. Geometry
checks do not establish physical fit; use [fit coupons](fit-coupons/README.md)
before committing to a full print. See the [V4 assembly guide](../../docs/ENCLOSURE_V4.md).

## Sources and earlier fit variants

The base parametric model is [enclosure_v4.scad](enclosure_v4.scad). Wrapper
sources select each published fit revision; matching JSON files record geometry
checks. Earlier variants are retained for existing prints and fit investigations:

- [V3 prototype](../../docs/ENCLOSURE.md) and [V2 source](enclosure_v2.scad)
- [Faster-print front](../../docs/FRONT_FAST_PRINT.md) and [base](../../docs/BASE_FAST_PRINT.md)
- [3.3 mm CYD seats](../../docs/FRONT_CYD_3P3MM.md) and [M2.5 pilots](../../docs/CYD_M25_PILOTS.md)
- [Reinforced tie anchors](../../docs/REINFORCED_TIE_ANCHORS.md)
- [Face-entry case screws](../../docs/BASE_FACE_SCREWS.md)
- [Open battery area](../../docs/BASE_OPEN_BATTERY.md) and [bottom power USB opening](../../docs/BASE_POWER_USB_BOTTOM.md)
- [Flat antenna ledges](../../docs/ANTENNA_FLAT_LEDGES.md)
- [GPS pins-down fit](../../docs/GPS_PINS_DOWN.md), [solid rims](../../docs/GPS_SOLID_RIMS.md), and [tapered rims](../../docs/GPS_TAPERED_RIMS.md)
- [Historical GPS screw posts](../../docs/NEO6M_SCREW_POSTS.md) and [lowered Heltec posts](../../docs/HELTEC_POSTS_LOWERED_5P2MM.md)

The [export helper](../../tools/export_enclosure.ps1) reads sources from this
folder and writes new renders under ignored `build/enclosure-v4/` by default.
Fit-coupon and plate-layout tools use this folder for their published inputs.

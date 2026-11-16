# Enclosure files

All OpenSCAD sources, published STL exports, JSON geometry reports and fit
coupons live in this folder. Run tool commands from the repository root. Part
names and geometry are unchanged by the repository reorganization.

## Current split rear and power pocket

- [Main back piece](rear-power-pocket-light-main.stl)
- [Latest pocket: fit10, PCB ledges and 2 mm extra switch clearance](rear-power-pocket-fit10-height-plus2.stl)
- [Latest pocket source](enclosure_rear_power_pocket_fit10_height_plus2.scad)
- [Dimensions, fit history and assembly limits](../../docs/POWER_POCKET_FIT2.md)

User references: charger/boost carrier 70 x 30 x 15 mm; toggle switch
14 x 8.55 mm. The 104 x 124 mm V4-derived shell has a 32 mm main-body depth;
fit10 reaches 51.5 mm at the pocket. The pocket retains three original screw
positions and the main back interface. Earlier exported revisions are retained.
The latest geometry is mesh-checked; physical fit and final front-case port
alignment remain to be verified. The desk shoes were removed at user request.

## Earlier V6 landscape proposal

[Standalone OpenSCAD source](enclosure_v6_slim.scad) and
[dimensions, parts and measurement checklist](../../docs/ENCLOSURE_V6_SLIM.md).
112 × 108 × 32 mm; landscape CYD at the top, solid lower grip, internal Heltec
with four pins, horizontal single 18650
holder, 25 × 20 mm USB-C power board, 12 mm K-pad button and ATGM336H.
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

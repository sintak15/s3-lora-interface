# Fit20 handheld: higher CYD and hidden Heltec

This prototype keeps the **104 x 124 x 32 mm** main body and the current
Fit18 battery/MAX/power-board pocket. Maximum depth stays **57.5 mm**.
The pocket position, four mounting posts, USB opening, switch, floor and
board ledges are unchanged. The main case has not been enlarged for a stand.

The portrait CYD moves **20 mm right and 13 mm toward the top**, from X=7,
Y=11 to X=27, Y=24. Its board is centered horizontally at X=52. The visible
screen opening has about **32 mm of continuous front face below it** and
23 mm above it. There is one display opening; the Heltec is entirely internal.

## Files

| Part | Print file |
| --- | --- |
| New front | [handheld-fit20-front.stl](../hardware/enclosure/handheld-fit20-front.stl) |
| Matching back | [handheld-fit20-back.stl](../hardware/enclosure/handheld-fit20-back.stl) |
| Removable internal board carrier | [handheld-fit20-carrier.stl](../hardware/enclosure/handheld-fit20-carrier.stl) |
| Existing pocket, reuse unchanged | [rear-power-pocket-fit18-battery.stl](../hardware/enclosure/rear-power-pocket-fit18-battery.stl) |
| Editable model | [enclosure_handheld_fit20_top_cyd.scad](../hardware/enclosure/enclosure_handheld_fit20_top_cyd.scad) |

Print the three new parts separately, at 100% in millimetres, in the supplied
orientations. The front and back lie on their exterior faces; the carrier
lies flat. The front's antenna guides extend across the seam, so its STL
is taller than the 16 mm shell half. Inspect the top antenna bore and small
alignment lip in the slicer for any local support needs. Retain the existing
pocket and its fitted battery, MAX and power
assembly. The back uses the latest Fit19 hole orientation, not the earlier
Fit18 back orientation. The new front/back are the matched body pair.

## Internal arrangement

A removable open carrier screws to four front-shell posts outside the CYD's
PCB footprint. It holds the screenless Heltec behind the CYD and provides
an adjacent GPS receiver bay. Removing the carrier exposes the CYD screws
and connections. The existing speaker moves to the lower rear, behind a grille
that remains below the pocket. The radio antenna bulkhead is on the top wall.

The GPS patch faces the top wall, with its ceramic face toward +Y, rather
than competing with the centered CYD for front-face space. Its guides leave
the backing/coax feed area open. Fit20 does not establish reception or RF
performance; check the real patch carrier, coax bend and receiver before printing.

| Item | Modeled reserve or retained dimension |
| --- | --- |
| Heltec, including pins | 25.7 x 52 x 15.3 mm |
| Heltec clearance to rear plane | 1.6 mm |
| GPS board, provisional earlier NEO envelope | 36.58 x 25.93 x 11.15 mm |
| GPS patch | 25 x 25 x 7.5 mm, rotated toward top |
| Speaker housing | 40.8 x 28.2 x 10.3 mm |
| CYD mounting pitch | 42 x 78 mm |
| CYD PCB support plane | 5.7 mm above exterior face |
| Carrier clearance above modeled CYD rear parts | 1.6 mm |
| Pocket interface | Original Fit19 locations, 3.2 mm back clearance holes |

The GPS board reserve is from the earlier measured NEO assembly. It is not a
new measurement of the GY-NEO8MV2. The Heltec reserve retains the full previous
pin-inclusive height even though its OLED is absent. Carrier guides do not
define exact PCB mounting holes or pin clearances. Use insulating pads and
removable straps only on clear PCB margins; check real contact points first.
The MAX placement within the preserved pocket has not been remodeled.

The CYD posts retain the user's measured 3.3 mm height above 2.4 mm local
lands and 1.8 mm blind pilots. The earlier assumed glass thickness remains
provisional; the model does not establish flush glass fit. Carrier posts have
2.5 mm pilots and the carrier has 3.2 mm clearance holes. M3 x 4 mm carrier
screws give about 2.4 mm engagement through the 1.6 mm carrier; check screw
head and module clearance on the real assembly. Existing pocket pilots remain
2.5 mm, and main-case fastener geometry remains the prior front-entry pattern.

## Geometry checks

Regenerate STLs, reports and preview images with:

```powershell
python tools/export_handheld_fit20.py --preview
```

The exporter checks one closed, consistently wound solid on the bed per part,
modeled hardware/plastic intersections, shell/carrier joints, CYD and charger
cable approach reserves, and open pocket mounting holes. Contact checks use
0.02 mm tolerance. It hashes the existing pocket and source to verify they
were not changed. Per-part JSON files record dimensions, volumes and hashes.

These are first-fit parts. Physical module fit, wiring room, screw retention,
loaded balance, print time and strength have not been verified. The 32 mm
lower grip dimension describes the exterior front face, not an empty internal
cavity: the speaker and CYD USB approach use some of the space behind it.

![Front with one higher, centered CYD opening](images/handheld-fit20-front-view.png)

![Internal carrier and component reserves](images/handheld-fit20-internal.png)

![Separated enclosure parts](images/handheld-fit20-exploded.png)

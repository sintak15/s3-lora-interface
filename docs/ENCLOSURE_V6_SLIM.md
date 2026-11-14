# V6 slim enclosure: landscape screen and lower grip

Open [enclosure_v6_slim.scad](../hardware/enclosure/enclosure_v6_slim.scad) in
OpenSCAD. Default exterior dimensions are **112 × 108 × 32 mm** (width ×
length × thickness), excluding the antenna and button. This is approximately
40% less bounding-box volume than the original 104 × 124 × 50 mm V4.
Earlier enclosure sources remain unchanged.

This mechanical prototype retains an ADS1115-sized auxiliary mount from the
earlier build. Current firmware uses MAX17048; its breakout fit has not been
verified against this mount. See [current wiring](WIRING.md).

## Top edge and screen position

**Y=0 is the top edge**: the far edge above the screen in the front preview,
as identified by the user. Y increases toward the lower grip edge at Y=108.
X runs left to right in the front face's drawing plane; Z runs front to rear.

The CYD is physically rotated 90 degrees, with its USB connector facing right.
The landscape opening is **67.2 × 48 mm**, centred at X=56 and extending from
Y=7 to Y=55. This leaves **53 mm of uninterrupted front face below the opening**
for holding the device. The 86 × 50 mm PCB sits at XY 12.82/6; its 78 × 42 mm
mounting-hole pitch follows that rotation. The 0.18 mm X adjustment centres the
measured glass opening rather than assuming it is centred on the PCB.

The battery holder is horizontal across the lower grip. The Heltec and speaker
sit behind the screen. GPS/ADS parts occupy the internal row between the screen
and holder, beneath a solid face. There are no Heltec OLED, temperature, light
or keypad openings. The external K-pad control is a power button.

This change rotates the physical board and mounts only. The running firmware's
portrait UI is unchanged; a readable landscape UI requires separate firmware
layout/rotation work before using the display in this orientation.

## Files and views

- [Front shell STL](../hardware/enclosure/slim-v6-front.stl)
- [Rear shell STL](../hardware/enclosure/slim-v6-rear.stl)
- [Two Heltec crossbars](../hardware/enclosure/slim-v6-heltec-brackets.stl)
- [GPS carrier retaining frame](../hardware/enclosure/slim-v6-patch-retainer.stl)
- [Small fit samples](../hardware/enclosure/slim-v6-fit-coupon.stl)
- [Front appearance](../hardware/enclosure/slim-v6-landscape-front.png)
- [Exploded layout](../hardware/enclosure/slim-v6-exploded.png)

Choose `part`: `front`, `rear`, `assembled`, `exploded`, `components`,
`heltec_brackets`, `patch_retainer`, `fit_coupon` or `print_layout`.
F5 shows hardware envelopes and dark screen glass; these preview items never
enter STL exports. F6 renders the printable geometry. Both shell STL files
have their exterior skin on the print bed. The rear is reflected into place
only for assembly views.

## Hardware layout

Positions are lower numerical X/Y corners in the assembled frame. Envelope
heights include components/pins and must be checked on the actual modules.

| Item | X × Y × Z mm | XY position and mounting |
| --- | --- | --- |
| CYD | 86 × 50 × 9.5 | 12.82/6; rotated board, four M2 pilots |
| Single 18650 holder | 76.4 × 22.6 × 20.9 | 18/77.4; horizontal, straps across short axis |
| Screenless Heltec | 25.7 × 52 × **10 assumed** | 38/22; flat supports, two M2 crossbars |
| USB-C power board | 25 × 20 × **8 assumed** | 84.8/48; right-facing charging port at Y=58 |
| ATGM336H breakout | **18 × 18 × 8 assumed** | 45/58; front mounts |
| GPS patch/carrier | **18 × 18 × 7.6 assumed** | 14/58; ceramic toward plastic front |
| ADS1115 | **28 × 18 × 10 assumed** | 75/58; board rotated to follow row |
| Oval speaker | 40.8 × 28.2 × 10.3 | 68/10.8; sound toward rear grille |

The holder dimensions are user-confirmed. CYD/speaker dimensions come from
previous measurements. Only the power board's 25 × 20 mm outline is established
by its image: the 13 mm dimension is not assumed to be its height or a hole pitch.
GPS, antenna and auxiliary-board dimensions remain provisional. The ADC
envelope is historical; current MAX17048 wiring uses no resistor divider.
Measure the actual MAX breakout and mounting holes before printing.

## Heltec mounting

The Heltec uses only GPIO38, GPIO39, 5V and GND. GPIO38 receives from CYD21;
GPIO39 transmits to CYD14. Two removable straight bars span the board at
24 and 40 mm from its Y end; move `heltec_bar_ys` away from actual solder pads.
Bar bridges clear the nominal component envelope by 0.6 mm. Narrow 0.7 mm feet
contact only clear PCB edge margins, not components or pins. Check `heltec_pcb_t`
and the underside supports against the actual screenless board. The 10 mm full
height includes its four individual pins; old full-height headers are not assumed.

Print bars face-down, feet upward. M2 self-tapping screws around 6 mm long are
a starting point through the 2.4 mm bars: verify engagement and avoid bending
the board. Heltec USB is serviced with the rear removed.

## Ports, button and clearances

The right side has two separate service openings: CYD USB at Y=31, assembled
Z=11, and charging USB at Y=58. The CYD cable-boot opening crosses the seam and
has matching notches in both shells. Measure actual USB offsets and plug boots;
the CYD connector is recessed approximately 11 mm from the inner wall, so verify
that the plug fully seats and enlarge/reposition the opening if necessary.
SD access is through the open rear; the optional side slot stays disabled until
its new connector location has been measured.

The SMA bulkhead has a 6.5 mm hole in the **top wall**, centred at X=48, Z=23.
Its nominal internal keepout is 12 × 9 × 12 mm.

The normally-open momentary K-pad button fits a **12.4 mm hole in the left wall**,
at Y=42, Z=21. Its supplied 12 mm mounting barrel, 14.3 mm flange and 23 mm rear
projection fit the 2.2 mm wall (maximum stated panel thickness: 5 mm). A
28 × 16 × 16 mm keepout includes 5 mm terminal/wire space. Confirm actual nut
clearance and insulate terminals. Connect the K interface according to the
module supplier's diagram; its return terminal cannot be established from
an enclosure model. This is not a maintained battery-isolation switch.

The current nominal layout leaves 2.8 mm between CYD and Heltec crossbars,
5.8 mm to the Heltec envelope and 5.1 mm to the speaker. The button keepout has
0.8 mm to the rear inner skin and 1 mm above the CYD envelope in Z. Check these
against actual solder tails and insulation. The holder no longer stacks under
the CYD; it has 4.3 mm to the front inner skin in its own lower bay.

## Before printing

1. Measure complete power-board height, GPS/ADC envelopes, antenna carrier,
   Heltec pins and all connector offsets. Adjust their parameters before full shells.
2. Confirm antenna carrier has at least a 0.8 mm clear perimeter. Its supports
   rise to the carrier underside, not the ceramic face. The separate frame has
   four M2 clearance holes, matching 1.6 mm pilot posts, and a 0.3 mm retention
   gap. Do not compress ceramic or coax; redesign if the carrier lacks clear edges.
3. Print the fit samples first, then shells at 100% scale. A starting profile is
   0.2 mm layers and 3–4 walls. Verify the small strap tunnels bridge cleanly.
4. Use insulating spacers where board pads would touch solder or components.
   Strap the holder housing, not exposed cell contacts, and keep speaker ties
   clear of the cone. Keep wires out of the seam and PCB clamp contact areas.
5. Front CYD pilots are 1.8 mm for M2; case front pilots are 2.6 mm, with 3.4 mm
   rear clearances for M3. Rear bosses are 18 mm deep: approximately M3 × 22 mm
   gives 4 mm engagement. Choose actual screw lengths after measuring, never
   bottoming into the front skin. Do not force unsuitable machine screws into pilots.

The replacement power module's electrical protection, output current, switching
and load-sharing behavior require its own documentation. Earlier TP4056/MT3608
wiring instructions do not establish this board's connections. The K button may
stop the 5V output while leaving the cell live. Follow the
[MAX17048 power-off checks](BATTERY_STATS.md), including I2C backfeed checks
in USB/charging/power-off combinations.

## Validation and exports

Default rectangular envelopes are checked for overlap, including panel bodies
and Heltec bar clearance. Shells are checked with OpenSCAD hard warnings,
closed-edge STL validation and a shell intersection check excluding the coincident
seam plane. These establish nominal geometry, not measured hardware fit, wire
routing, screw access, thermal/RF performance or weather resistance.

```powershell
& 'C:/Program Files/OpenSCAD/openscad.com' --hardwarnings --export-format binstl -o hardware/enclosure/slim-v6-front.stl -D 'part="front"' hardware/enclosure/enclosure_v6_slim.scad
& 'C:/Program Files/OpenSCAD/openscad.com' --hardwarnings --export-format binstl -o hardware/enclosure/slim-v6-rear.stl -D 'part="rear"' hardware/enclosure/enclosure_v6_slim.scad
```

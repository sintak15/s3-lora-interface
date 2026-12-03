# Compact handheld: Fit1 body and Fit3 power pocket

This is the first printable prototype of the 84 x 130 x 38 mm enclosure with
the OLED-free Heltec hidden behind the CYD. Maximum depth at the removable
power pocket is 51.5 mm. All three pieces below are required for this case.
The latest Fit3 pocket extends both PCB ledges from 5 mm to 8 mm inward while
keeping their height at 5 mm. It fits the same Fit1 front and rear; only the
pocket needs reprinting for this change. These parts do not mate with the
older 104 x 124 mm front/back or fit11 pocket.

## Print these three files

| Part | STL | Purpose |
| --- | --- | --- |
| Front shell | [compact-handheld-fit1-front.stl](../hardware/enclosure/compact-handheld-fit1-front.stl) | CYD bezel/posts, GPS antenna cradle, MAX cradle, switch half-slot |
| Main rear shell | [compact-handheld-fit1-rear.stl](../hardware/enclosure/compact-handheld-fit1-rear.stl) | Hidden Heltec/GPS/holder/speaker cradles, rear grille, seam lip, SMA bore and pocket attachment |
| Shallow power pocket, Fit3 | [compact-handheld-fit3-power-pocket.stl](../hardware/enclosure/compact-handheld-fit3-power-pocket.stl) | 74 x 34 mm cavity, extended PCB ledges and full USB U-slot |

Print at 100% scale in millimetres. The supplied orientations have the flat
outside faces on the bed and the cavities up. The front and rear each occupy
84 x 130 mm; the pocket occupies about 78.8 x 50 mm including its three tabs.
Internal mounts extend across the seam; adding the separate STL Z-heights does
not give the assembled depth.

For the existing 0.4 mm nozzle / 0.32 mm layer profile, a starting point is
three walls and five top/bottom layers. The thin rear and pocket floor are
1.6 mm. Keep thin-feature handling enabled for the 1 mm receiver/holder rails.
No large supported roof is present: the screen and USB openings are open,
and keeper overhangs are short. Inspect the slicer preview; use local support
at the small horizontal SMA bore or keeper tips if your printer needs it.
The entry rails need some compliance; seat parts gently rather than forcing
components against a rigid keeper.

## Mounting and access

The front has one touchscreen opening and no Heltec OLED window. Existing
measured CYD hole spacing is 42 x 78 mm. Its four posts have 1.8 mm pilots;
M2 x 6 mm screws are a trial starting length through the PCB. Check the actual
board holes, screw engagement and tip clearance before tightening.

The hidden Heltec, GPS receiver, battery holder and speaker use short edge
channels with ramped entry keepers. Tilt one clear edge under a keeper before
seating the opposite edge; the channel loading ends are also open before
assembly. Keep pressure on clear PCB/holder/housing margins, away from pins,
connectors and components. The oval speaker is held at its middle side rims
and short end stops, with its sound face toward the lower rear grille.
Optional safety-tie tunnels are provided where an outside rail is accessible.
Verify clear board-edge margins on the actual modules before using them.

The Heltec keeps the conservative 25.7 x 52 x 15.3 mm pin-inclusive envelope.
If removal of the OLED leaves play, use insulating spacers on clear PCB
margins; never preload pins or components. The GPS receiver cradle assumes
an 18 x 18 x 8 mm assembly. The antenna bay has 25.6 mm clear width and an
assumed 25 x 25 x 4 mm ceramic / 1.6 mm backing PCB. It uses a padded rear
PCB-edge keeper and side guides. Secure the PCB backing with removable
insulating tape and approximately 0.8 mm foam where needed; do not clamp the
ceramic face. Its feed connection stays in the open centre. Actual antenna
PCB and feed dimensions may require adjustment.

The main-body seam closes around the top switch slot, 14.3 x 8.85 mm for the
measured 14 x 8.55 mm switch. The larger body reserve is provisional. The
top SMA bore is provisionally 6.5 mm through a reinforced panel: confirm your
bulkhead's diameter, thread length, nut and pigtail bend. The CYD has an
18 x 11 mm lower USB access tunnel. Heltec USB and SD service are internal;
open the case and lift a module from its cradle if access requires it.

## Power pocket

The pocket is 13.5 mm deep beyond the main back. Its PCB support plane stays
at Z=44.9 mm, 5 mm above the 1.6 mm floor. The two 8 mm end ledges support
the ends of the 70 x 30 x 15 mm power assembly in the 74 x 34 mm cavity.
Secure the PCB by its clear end margins with removable insulating tape before
closing the case; these ledges support it rather than clamping its components.
Check the real PCB edges and solder tails against the ledges.
Each ledge extends 3 mm farther into the cavity than Fit2, leaving a 58 mm
clear span between them. On the centered 70 mm PCB envelope this gives 6 mm
of nominal end bearing per side, rather than 3 mm.

USB access is an 18 mm wide U-slot from the mating rim all the way to the
floor, 11.9 mm deep. It stays at the opposite end of the same long wall,
15 mm from the exterior short wall. A matching relief in the main rear gives
the cable housing room below the pocket rim. The toggle switch is in the
main body and no longer shares the power-board pocket.

Attach the pocket from inside the rear shell using its three 2.3 mm clearance
holes into 1.6 mm pocket pilots. M2 x 8 mm is a trial starting length. The
three locations avoid the charger approach; the fourth corner has no screw.
Four M3 x 25 mm case screws are a trial starting length through the front
into 2.6 mm blind rear pilots, providing about 9 mm nominal engagement.
Verify thread choice, pilot fit and actual engagement without forcing screws.
The pocket serves as a rear prop; no separate printed shoes are included.

## Suggested first assembly

1. Dry-fit each module in its cradle before adding wiring or screws. Check the
   antenna backing/feed and switch/antenna connector reserves first.
2. Fit the hidden Heltec, receiver, battery holder and speaker to the rear.
   Route their wires through the open spaces between cradles, clear of the
   speaker diaphragm and screw pilots.
3. Fit the CYD, MAX and GPS antenna to the front. Verify the intended 2 mm gap
   behind the CYD at the holder, 1.8 mm at the Heltec, and 1.3 mm holder-to-rear
   gap; these are envelope allowances, not guaranteed cable space.
4. Fit and secure the power assembly in the pocket, check its cable passage,
   then fasten the pocket to the rear from inside. Install the top bulkhead
   and place the switch before closing the main-body seam.
5. Bring the shells together without screws first. Nothing should need force.
   Check that the seam closes before installing the four case screws.

## Source and validation

[Parametric source](../hardware/enclosure/enclosure_compact_hidden_heltec.scad).
Reproduce exports and checks with:

```powershell
python tools/export_compact_enclosure.py --preview
```

Per-part [front](../hardware/enclosure/compact-handheld-fit1-front.json),
[rear](../hardware/enclosure/compact-handheld-fit1-rear.json) and
[pocket](../hardware/enclosure/compact-handheld-fit2-power-pocket.json) reports
record source/artifact hashes, dimensions, volume and bed contact. Each STL
is one connected, closed, consistently wound solid on the print bed.
Boolean checks show no material collisions between the modeled hardware and
plastic, or between shell pieces. These checks shrink hardware by 0.02 mm and
separate mating planes by 0.02 mm to ignore coincident contact surfaces.

These checks do not validate physical fit, connector measurements, wire bends,
clip compliance, screw holding strength, antenna performance or weather sealing.
This is a first-fit print set, not a physically tested production enclosure.

![Assembled printed geometry](images/compact-handheld-fit1-assembled.png)

![Front mounting layer: blue CYD, green MAX, orange antenna](images/compact-handheld-fit1-front-deck.png)

![Rear layer: cyan hidden Heltec, orange receiver, pink holder, purple speaker](images/compact-handheld-fit1-rear-deck.png)

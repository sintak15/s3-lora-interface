# M8N GPS diagnostics

The M8N connects to CYD GPIO2 RX at **9600 baud, 8N1** by default from v0.1.119.
Connect GPS TX to GPIO2 and GND to system ground; supply VCC according to the
actual breakout rating. Leave GPS RX and PPS disconnected. There is
no direct GPS-to-Heltec wire. See the [complete wiring guide](WIRING.md).

USB command `gps` reports raw byte count, last-byte age, checksum-valid NMEA
sentences, checksum failures, fix-bearing sentences, satellites used, satellites
in view when reported, and fresh-fix status. Mesh position messages are counted
separately and do not prove local GPS reception. System > GPS displays receiver
health before a fix; missing or stale satellite data is unknown rather than zero.

Observe reception without changing GPS or Heltec settings:

```powershell
python tools/gps_diagnostics_usb.py --port COM12 --duration 35 --interval 5 --output build/gps-observation.json
```

Replace COM12 with the device's actual port. The script opens USB without
asserting DTR/RTS and records health/configuration metadata without coordinates.

1. Check common ground, breakout supply and TX-to-GPIO2 wiring.
2. Run `gps` and confirm raw bytes and checksum-valid NMEA counts increase.
3. Place the antenna outdoors with a clear sky view; first acquisition can take
   several minutes. Confirm a fresh fix and map position.
4. If bytes arrive without valid sentences, inspect a short UART sample for
   baud, GP/GN talker IDs and checksum integrity.
5. Enable sharing separately using the [Heltec GPS sharing guide](GPS_SHARING.md).

`gps config`, `gps rate` and `gps save` are unavailable in the receive-only build.
`gps share setup`, `gps share on` and `gps share off` control Heltec sharing.
Compilation and protocol tests do not establish physical reception or antenna fit.

## Wi-Fi UART inspection (v0.1.115)

Use the device's configured web authentication for `/diagnostics/gps`.
GET returns health counters and the most recent 256 wire bytes as `sampleHex`.
This sample can include coordinates; it is separate from the health-only field
report. `bytesAtBaud`, `printableAtBaud`, `zeroAtBaud`, `nmeaAtBaud` and
`ubxAtBaud` restart when a baud test begins. Lifetime counts remain cumulative.

POST accepts URL-encoded form fields:

| Fields | Effect |
| --- | --- |
| `action=baud&baud=38400` | Temporarily change only the CYD UART speed and clear the sample |
| `action=read-rate` | Poll u-blox CFG-RATE at the current speed without changing receiver settings |
| `action=save-baud` | Save the CYD UART speed for reboot, after valid NMEA or UBX has been received at that speed |

Supported test speeds are 4800, 9600, 19200, 38400, 57600, 115200, 230400,
460800 and 921600 (the last two added in v0.1.116).
The status API and CYD GPS screen show the actual listening speed. Temporary
tests revert to the saved speed on reboot. A scan should restore its original
speed if no checksum-valid protocol is found. Do not infer the baud from raw
byte counts alone.

Increasing bytes with no valid NMEA can mean the wrong baud, binary-only output,
or a signal/power problem. A cumulative count with an increasing last-byte age
means no recent reception. A satellite fix is separate from valid UART reception.
For an ATGM336H, `GPS_RECEIVER_UBLOX=0` disables receiver polls; current RX is IO2.

## Permanent receive-only IO2 wiring (v0.1.119)

GPS RX defaults to IO2 and GPS TX is unassigned (`GPS_TX_PIN=-1`). GPS RX on
the receiver stays disconnected; IO3 is unused. The Heltec UART starts normally
on CYD RX21/TX14 at 115200 baud, connected to Heltec TX39/RX38.
IO2 reception no longer sets `gpsRadioSuspended`, and reboot retains these
assignments without an `rx-pin` request. Saved TX-enable preferences cannot
enable a transmitter; `action=transport&txEnabled=1` is rejected.

Receiver identity remains `u-blox`, while receiver configuration capability is
false and the control state is `receive-only`. The touchscreen disables receiver
configuration buttons, and `action=read-rate` returns 409 without queuing a
command. NMEA reception and GPS sharing remain available. `save-baud` can store
the verified normal IO2 baud and receive flags without changing the receiver.

The following IO3/IO21 and temporary IO2 observations describe earlier builds.

## CYD input isolation (v0.1.116)

`/diagnostics/gps` now reports actual UART baud, readiness, pad logic level,
TX enable and RX inversion. `action=transport&baud=9600&txEnabled=0&rxInverted=0`
restarts only the CYD UART in receive-only mode. The TX pad becomes an input
with a weak pull-up. `rxInverted=1` tests inverted reception; TX polarity does
not change. Temporary settings revert to the saved settings after reboot.
`action=save-baud` stores baud and transport flags only after valid NMEA or a
non-poll UBX frame. Echoed query packets increment `gpsUbxPollEchoes` rather
than `gpsUbxReplies` and cannot alone authorize saving a tested baud.

`action=sample-line` polls the RX pad for 20 ms and returns high/low time,
edge count and bounded pulse-width samples. This software sample can miss
short transitions and is affected by interrupts. A reported LOW also needs
the pad/input configuration and external voltage checked before concluding
that a wire or pin is faulty.

On 2026-12-02, the GY-NEO8MV2 connected through COM8 at 9600 8N1 produced
77 checksum-valid NMEA sentences with no checksum failures in a seven-second
capture. Read-only UBX queries identified ROM CORE 3.01 / SPG 3.01, protocol
18.00, UART1 at 9600 with NMEA and UBX output enabled, and a 1000 ms measurement
period. RMC status V and GGA fix quality 0 indicated no position fix during
that capture. No receiver configuration was changed.

A subsequent adapter-to-CYD test produced no received test sentences at IO3;
20 ms software samples remained LOW even during idle/BREAK switching. The
user is replacing the CYD/GPS signal wires. This isolates a receive-path issue
but does not by itself prove a damaged GPIO. Firmware v0.1.116 was OTA-flashed;
the previously saved normal 9600-baud transport settings were restored.

For a direct adapter test, disconnect GPS TX before driving CYD IO3 from
adapter TX. Use common ground and compatible 3.3 V logic; leave adapter VCC
unconnected to the independently powered CYD. Remove adapter TX before
reconnecting GPS TX. A synthetic GPTXT sentence tests checksum reception
without supplying a position or time fix.

## Temporary IO21 receive test (v0.1.117)

IO21 is normally the Heltec UART receive pin. For this diagnostic only,
disconnect Heltec TX from IO21 before connecting GPS TX there. Keep GPS RX
on IO2 and share ground. Two external transmitters must not share IO21.

Authenticated POST `/diagnostics/gps` with `action=rx-pin&pin=21` suspends the
Heltec UART and restarts the GPS UART on IO21. `gpsRxPin`, `uartRxPin` and the
CYD screen show the selected pin; `gpsRadioSuspended=true` identifies the test.
A baud change alone does not change receive pins. UART baud remains 9600 by
default. GPS sharing waits for the suspended Heltec link during this test.

In v0.1.117 only normal GPS RX (IO3) and Heltec RX (IO21) are accepted. Arbitrary pins are
rejected. This selection is temporary and cannot be saved as the normal boot
configuration. Reboot restores IO3 and the Heltec UART. To return explicitly,
move GPS TX back to IO3, use `action=rx-pin&pin=3`, and reconnect Heltec TX to
IO21 only after GPS TX has been removed from IO21.

The diagnostic response also includes RX input/output enable, pull-up/down,
and mux-function readback. UART startup explicitly enables the RX input buffer
while preserving the UART route. These fields help distinguish software pad
configuration from an input held low by the external signal path.

## IO21 result, 2026-12-02

With Heltec TX physically disconnected, the user's GPS TX was moved to IO21.
Firmware v0.1.117 was OTA-flashed and the temporary pin test selected through
`/diagnostics/gps`. The UART reported RX21 at an actual 9600 baud, input enabled,
output disabled and normal idle HIGH. A burst sample measured 115 edges in
20 ms, with the shortest observed pulse around 102 us.

The receiver produced 100 valid NMEA sentences in the first observation and
later more than 1600, with a fresh position fix and 11-12 satellites used.
One initial checksum failure did not increase during subsequent observations.
This establishes working GPS reception and parsing through IO21. The original
IO3 signal path remains suspect; these tests do not alone distinguish a wire,
connector or pad fault. No receiver configuration was changed.

A read-only CFG-RATE request sent through CYD IO2 still timed out in this wiring
state. Position reception works independently of that receiver-control path.
The temporary IO21 route remains active with the Heltec UART suspended until
a normal pin is selected or the unit reboots. Both GPS and Heltec TX must not
be connected to IO21 together. A permanent pin arrangement is still required
to run GPS and the Heltec link simultaneously.

## Temporary IO2 receive test (v0.1.118)

Disconnect GPS RX from IO2 before connecting GPS TX there. GPS RX remains
disconnected for this receive-only test. Keep common ground. Heltec TX remains
physically disconnected from IO21 during the diagnostic sequence.

Authenticated POST `/diagnostics/gps` with `action=rx-pin&pin=2` selects IO2,
automatically disables GPS UART transmission and suspends the Heltec UART.
The same pin whitelist now accepts IO2, IO3 and IO21. Enabling transmission
while receiving on IO2 is rejected before changing the UART or pin mode.

This diagnostic build always starts with GPS transmission disabled, ignoring
the saved transmit preference, so reboot cannot drive IO2 against GPS TX.
RX selection is temporary: reboot restores IO3 and the Heltec UART, with GPS
transmission still disabled. Neither IO2 nor IO21 test settings can be saved.
Receiver configuration polling is unavailable while transmission is disabled.
The baud, pad configuration, raw byte and valid NMEA checks are unchanged.

### IO2 result, 2026-12-02

After the user confirmed GPS TX alone on IO2 and GPS RX disconnected, v0.1.118
was built and OTA-flashed. Cold boot reported transmission disabled. The IO2
test received 8654 bytes and 169 checksum-valid NMEA sentences over six samples,
with zero checksum failures, at an actual 9600 baud. Pad readback confirmed
input enabled and output disabled; burst samples showed 115-120 edges per
20 ms and minimum pulse widths around 101-102 us. Fourteen satellites were
reported in view, but no fresh position fix was reported during this interval.

Malformed pin requests were rejected, as were attempts to enable transmission
on RX2, poll the receiver with TX disabled or save the temporary pin selection.
The test remains on RX2, receive-only, with the Heltec UART suspended. IO2 is
a working receive path; selecting it as the normal boot pin and restoring the
Heltec link would require a subsequent configuration change.

# M8N GPS configuration

The CYD receives NMEA from the u-blox M8N on GPIO2 at **9600 baud, 8N1**.
Connect M8N TX to CYD GPIO2 and leave M8N RX disconnected. Use common ground
and 3.3V UART logic. Supply voltage must match the breakout rating.
Use the [wiring guide](WIRING.md) for power and signal connections.

`GPS_RECEIVER_UBLOX=1` retains the u-blox receiver identity. `GPS_TX_PIN=-1`
configures receive-only operation; old saved TX-enable flags cannot allocate
or drive a transmit pin. Keep `AM2302_DATA_PIN=-1` for the absent sensor.
The API reports `gpsReceiver=u-blox`, `gpsConfigSupported=false` and
`gpsControlState=receive-only`. Receiver read/apply/save, rate, navigation,
power and SBAS controls are disabled. GPS reception and Heltec sharing work
independently of receiver configuration.

**System > GPS > Config > Adv > Use CYD GPS** configures position sharing
with the Heltec independently of receiver controls. See [GPS sharing](GPS_SHARING.md).
For reception checks, use [GPS diagnostics](GPS_DIAGNOSTICS.md).

The default boot assignments from v0.1.119 are GPS RX2/TX disconnected and
Heltec UART RX21/TX14. IO2 is no longer a temporary test that suspends the radio.
For an ATGM336H receiver, override `GPS_RECEIVER_UBLOX=0`; it also receives
on IO2 without receiver configuration commands.

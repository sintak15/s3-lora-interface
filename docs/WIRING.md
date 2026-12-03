# Current core wiring

The current build uses LCDWiki 2.8-inch ESP32-S3 CYD, Heltec V3.2,
M8N GPS, MAX17048 fuel gauge and the photographed 70 x 30 x 15 mm
USB-C charger/boost carrier. The current pocket includes a toggle-switch slot.
The earlier DWEII K-button board is an alternative proposal, not a confirmed
match for this carrier. No ADS1115 or battery divider is used.
No external temperature/humidity or light sensor is installed.

Disconnect battery and USB before changing connections. GPIO numbers below
belong to the named board, not physical header positions.

| Connection | Destination |
| --- | --- |
| CYD GPIO21 RX | Heltec GPIO39 TX |
| CYD GPIO14 TX | Heltec GPIO38 RX |
| GPS TX | CYD GPIO2 RX |
| GPS RX | Disconnected; no CYD GPS transmit pin |
| Module 5V output | CYD and Heltec 5V inputs |
| Module output ground | CYD, Heltec and GPS system ground |
| MAX SDA | CYD GPIO16 |
| MAX SCL | CYD GPIO15 |

GPS supply must match the breakout rating. Set Heltec Serial to PROTO,
115200 baud, RX38/TX39. GPS reception is on IO2 at 9600 baud, 8N1, with 3.3V logic.
GPIO3 is unused. Firmware starts GPS and Heltec UARTs together after every reboot;
The GPS UART has no transmit pin (`GPS_TX_PIN=-1`). Keep GPS RX disconnected.

Follow [MAX battery wiring and checks](BATTERY_STATS.md) before connecting the
gauge: it measures the battery side, with 3.3V-compatible I2C and no divider.
The exact breakout pinout and charger ground protection must be verified.
Power-off must not backfeed the CYD through I2C. Keep CYD BAT socket empty.
The speaker and MicroSD use built-in CYD connectors.

Set AM2302_DATA_PIN=-1 in local configuration for the absent outside sensor.
Use [build instructions](BUILD.md) to compile. After installation check touch,
radio, gauge readings against a meter, missing-gauge behavior and outdoor GPS.

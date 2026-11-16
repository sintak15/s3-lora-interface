# MAX17048 battery monitoring

The current firmware uses a MAX17048 single-cell fuel gauge at I2C address
0x36 instead of ADS1115. Voltage and ModelGauge state of charge are sampled
once per second. Percentage comes directly from SOC, clamped to 0-100%; no
voltage-curve correction is applied. A missing gauge or invalid sample makes
battery measurements unavailable and is retried automatically.

## Current charger/boost assembly

The latest photographed assembly uses separate USB-C charger and boost modules
on a user-measured 70 x 30 x 15 mm carrier. The pocket includes a slot for a
14 x 8.55 mm toggle switch. Measure the actual module terminals, protection
and switch connections before final assembly; photo dimensions do not establish
charging current or load-sharing behavior. The DWEII K-button board belongs
to the earlier compact-board proposal, whose switching behavior must not be
assumed for this carrier.

The MAX monitors the battery side, never the boosted 5V output. The firmware
does not reset or quick-start the gauge on CYD boot, preserving its battery-side
operation across system power cycles.

The MAX17048 IC is battery-powered: its VDD is also its voltage measurement
input. Do not power that pin from CYD 3V3 to measure the cell. Some breakouts
have a separate logic VIN pin; consult the exact breakout schematic.

| Signal | Connection |
| --- | --- |
| MAX battery input | Single-cell positive, not 5V output |
| MAX ground | Battery reference; verify charger protection topology before joining to system ground |
| SDA | CYD GPIO16 |
| SCL | CYD GPIO15 |
| I2C pullups / separate supported logic supply | Switched CYD 3V3; never battery or 5V |
| ALERT / QSTART | Leave disconnected for polling |

Final BAT/VIN/GND wiring depends on the breakout and charger schematics.
Do not bypass protection by bridging separated battery/output negatives.
Verify the I2C interface cannot backfeed an unpowered CYD when system power is off,
including with either USB port connected. Keep the CYD battery socket empty.
No resistor divider or ADS1115 is used. No boosted-rail or light sensor is
installed; their legacy API measurements remain unavailable.

## Reported data

The API identifies MAX17048, reports SOC, version, raw SOC, voltage and signed
CRATE (%/hour). A failed CRATE read invalidates rate alone. Failed essential
reads invalidate battery data; stale readings are not presented as current.
CRATE is a modeled SOC rate, not measured current or charger detection.
Charging status and runtime remain unknown. Sustained low-voltage alerts
remain at 3.65V and 3.50V for 30 seconds and do not replace cell protection.
Existing SD logs retain their column layout and now populate gauge-valid,
SOC, VCELL and CRATE fields. No reset/configuration writes are performed.

Check the gauge voltage against a meter, verify SOC is plausible, disconnect
the gauge with power removed to verify unavailable/recovery behavior, and
check power-off behavior before permanent assembly. Hardware testing is pending.

Reference: [MAX17048 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX17048-MAX17049.pdf).

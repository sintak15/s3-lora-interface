# CYD UART swap and firmware check - November 16, 2026

Firmware v0.1.113 was uploaded through authenticated OTA and restarted in app1.
A read-only diagnostic report confirms the active UART driver assignments:

| CYD | Heltec | Direction |
| --- | --- | --- |
| GPIO21 RX | GPIO39 TX | Heltec to CYD |
| GPIO14 TX | GPIO38 RX | CYD to Heltec |

This swaps only the CYD pins. Heltec RX38/TX39 and nominal 115200 baud are
unchanged. The UART driver reports ready, with actual baud 115211 (hardware
clock-divider result). Touch/MAX I2C remains SDA16 / SCL15.

The installed production image is 2,065,520 bytes. SHA-256 of the uploaded
local artifact is `c167185693f06e1ebf8c82f2b2a2afa20bd4ca2d3a47114e846803d010db496d`.
The device reports build Nov 16 2026 02:19:28 and source commit
`43b90fae1c5b0148d369088f3b1067a1f4c9d369`, with `sourceDirty=true`.
The repository sync follows the flash, so its new commit is not the build's
embedded commit. The uploaded artifact was built from the working-tree code
published in that sync; later changes are documentation only.

Pinned dependency checks, repository consistency checks, browser regressions,
verification firmware with compile-time regressions and production compilation
passed. After reboot, the active pins matched RX21/TX14. The initial
65-second observation showed a waiting link. A later readback confirmed a
responsive Heltec link: 58 decoded frames, zero decode errors, and the latest
radio response one second old. Firmware installation, active pin assignments
and radio communication are confirmed for that observation. This is a short
functional check, not a long-duration reliability test.

The November 14 check is historical. Raw status, settings, credentials,
binaries and device network identifiers remain in ignored local directories.

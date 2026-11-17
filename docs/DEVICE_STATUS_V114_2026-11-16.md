# CYD v0.1.114 device check - November 16, 2026

The production v0.1.114 image was installed through authenticated OTA and
restarted in app1. The device is ready for user testing. It includes color
emoji, richer blue panels and message cards, Family removal and automatic
US Central daylight saving time handling.

## Installed artifact

The local artifact is
`dist/s3-lora-interface-color-emoji-rich-ui-v0.1.114-20261116.bin`,
2,134,016 bytes. Its SHA-256 is
`fdd6ecac2d2437d1e6881b4c8255a460bdc9a4ff1b50f4e8f7901d5c74ff83d4`.
The device reports build November 16, 2026, 21:19:27. The embedded source identity
is `81cff15ab30c6ee735e068f3c8f7d43ca1a7a399`, with `sourceDirty=true`:
the requested repository sync follows the flash. The uploaded binary was built
from the firmware code published in that sync; subsequent edits are documentation.

The production image leaves 1,011,712 bytes free in the 3 MiB application slot.
Post-reboot readings showed 112 KiB free internal RAM, a largest internal block
of 72 KiB, about 6.44 MiB free PSRAM and approximately 8.8 GiB free SD.
The 6,878,252-byte Unicode 17 emoji pack remained ready after reboot, with
3,953 entries and zero read errors. It is stored on SD, outside the OTA slot.
See [asset generation, licenses and installation](CYD_COLOR_EMOJI.md).

## Verification

- Pinned dependency checks, browser regressions, repository checks, verification
  compilation with compile-time regressions and production compilation passed.
- All 3,953 standard emoji/component sequences passed exhaustive lookup checks;
  generated assets reproduced the recorded pack/header hashes. Invalid upload
  rejection preserved the installed valid pack.
- The device passed 86 LVGL layout checks across Normal and Readable modes,
  plus two emoji-fixture layouts and the Home/UI smoke checks. CRC-verified
  TFT captures showed color emoji, wrapped message cards and clear Home text.
  Fixtures neither transmit messages nor write test chat to SD.
- The production UI-inspection endpoint returns HTTP 404. The authenticated
  emoji status endpoint remains available.
- The Heltec link was responsive after the final reboot: 89 decoded frames,
  zero decode errors, UART RX21/TX14, actual baud 115211 (nominal 115200).
  MAX17048/touch I2C remains SDA16/SCL15.
- The former Family channel read back as disabled, unnamed and with zero key
  bytes. Primary settings were preserved during removal. Family chat fields
  and dedicated controls are absent; archived SD history remains.
- Status reports `America/Chicago`, synchronized UTC and the correct local
  CST time. The reported UTC epoch agrees with the host clock. Tests cover
  both sides of spring and fall transitions, year rollover and leap day.
  Canonical message storage remains UTC; display converts to CST/CDT.
- SD was available with zero reported SD errors during the short check.

These are build, display and short functional checks. They do not establish
long-duration reliability or a GPS position fix. Raw reports, captures,
credentials, network identifiers and firmware binaries remain in ignored local
directories. The [earlier November 16 UART check](DEVICE_STATUS_2026-11-16.md)
records the previous v0.1.113 deployment.

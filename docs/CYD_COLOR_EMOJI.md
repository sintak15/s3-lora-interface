# CYD color emoji and richer interface

The CYD renders full-color emoji inline using LVGL 8.3's image-font glyphs.
Message storage, browser responses and radio transmissions retain their
original UTF-8. Longest-sequence display shaping treats skin tones, flags,
keycaps and supported ZWJ combinations as single images.

The pack covers all 3,944 fully-qualified Unicode Emoji 17.0 sequences plus
nine standalone emoji components. Google Noto 3D artwork is pinned to commit
`99701e07d3d1fe1bdbcdb14964547f0fd592966f`. Sources, licenses and pack hashes
are recorded under [noto-emoji](../src/vendor/noto-emoji/manifest.json).

## Storage and memory

The measured pre-change device had 8.85 GiB free on SD and about 6.48 MiB
free PSRAM. Its 3 MiB OTA application slot had about 1.03 MiB remaining after
the v0.1.113 image. `freeSketchSpace` reports OTA slot capacity; it is not an
accurate subtraction of the current application's size.

After the v0.1.114 production flash, the image is 2,134,016 bytes, leaving
1,011,712 bytes in its 3 MiB application slot. The short live check measured
112 KiB free internal RAM, about 6.44 MiB free PSRAM and about 8.8 GiB free SD.
Storage is sufficient for this pack and the richer interface. See the
[installed-build verification](DEVICE_STATUS_V114_2026-11-16.md).

The complete color pack is 6,878,252 bytes (about 6.56 MiB), including 16 px
and 18 px images. It lives at `/s3-lora/assets/emoji17.pack` on SD, outside
the firmware and OTA partitions. The renderer uses a fixed 24-image PSRAM
cache (23,328 pixel bytes), rather than loading the whole collection. Lookup
metadata is compiled into flash; there are no network image downloads at
render time. The SD card must be present for the full color collection.

If the pack is missing, mismatched or unreadable, a neutral placeholder is
displayed; the original message remains available in storage and the browser.
Unknown sequences newer than Unicode 17 are not guaranteed to render.

## Reproduce and install the assets

```powershell
python tools/build_emoji_pack.py
```

Pillow 12.1.1 was used for the recorded hashes. Source PNGs are cached under
ignored `build/emoji-assets/`.
The generated binary is `dist/emoji/emoji17.pack`; its lookup table is
[EmojiData.h](../src/EmojiData.h). Keep the table and pack from the same build.

Install the generated pack using a local credentials JSON with `username` and
`password` fields. Keep that file out of Git:

```powershell
python tools/install_emoji_assets.py --base-url http://DEVICE --auth-file build/device-auth.json
```

Authenticated `POST /assets/emoji` accepts the pack as a multipart file upload.
It stages a fixed-path file and checks its header, exact size and payload CRC
before activation. No arbitrary SD path is accepted. `GET /assets/emoji/status`
reports readiness, Unicode version, count, cache hits/misses and read errors.
Existing map, message and other SD files are not overwritten.

## Interface treatment

Shared blue panels gain subtle gradients and stronger press feedback. Icons
use consistent category accents: green battery, turquoise GPS/maps, violet
messages and warm Wi-Fi. Home cards retain their positions, text hierarchy and
44 px minimum touch targets. Saved Normal/Readable modes remain supported.
The Home message preview and Public/Direct histories use color emoji.
No decorative animations or large background images are required.

Verification firmware adds a transient Public-chat emoji fixture through the
existing UI inspection endpoint (`screen=public`, `case=emoji`). It includes
ordinary text, wave, smile, heart, party, medium skin tone, US flag, keycap,
family and beer emoji. It neither transmits mesh messages nor changes SD history.
Production excludes UI inspection endpoints.

## Public and Direct messaging

The Family channel is disabled on the attached Heltec, with its settings/key
cleared. Its dedicated CYD page, web chat panel, send destination and old
provisioning preset are removed. Only Public and Direct are active. The old
secondary-channel SD history remains archived; no message history is deleted.
The primary channel and unrelated Heltec settings are preserved.

Native chat uses separate message cards with blue outgoing and white incoming
text. Recolor markup is disabled on these labels, so line wrapping and literal
hashes cannot expose color tags or swallow line breaks. The legacy formatter
also has command-state round-trip tests. Browsers continue escaping message
content as text.


## Central time and automatic DST

The CYD clock and CYD/browser chat display use US Central time. CST is UTC-6;
CDT is UTC-5. Current US transitions are the second Sunday of March at 02:00
standard time and the first Sunday of November at 02:00 daylight time. The
ESP32 timezone is `CST6CDT,M3.2.0/2,M11.1.0/2`; browser formatting explicitly
uses `America/Chicago`, independent of the browser's own timezone.

The system clock synchronizes with NTP when reachable. Fresh, valid GPS UTC
can seed an unsynchronized clock even before a position fix. Invalid GPS dates
are rejected. Stored/exported chat timestamps remain UTC with `Z`; only valid
headers are localized for display. Historical invalid dates are not guessed.
The status API exposes timezone, synchronization state, UTC epoch and local time.

Regression tests cover both sides of the spring/fall transitions, local-date
year rollover and leap-day handling. The rule follows [NIST DST guidance](https://www.nist.gov/pml/time-and-frequency-division/popular-links/daylight-saving-time-dst).

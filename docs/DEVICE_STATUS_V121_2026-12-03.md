# CYD v0.1.121 device check — December 3, 2026

The LCDWiki ESP32-S3 CYD was updated over Wi-Fi from v0.1.119 to v0.1.121.
The release combines the map layout update with the receive-only M8N wiring
and SD integrity safeguards developed after the previous repository update.

## Map screen

The map now uses 240 x 300 pixels below the status bar. Back, Home, zoom,
requested-level/coverage, Follow and recenter controls float over the map with
44-pixel minimum touch targets. The source/following badge and scale remain
fixed during dragging. Normal navigation returns when leaving Map.

Coverage supports six tiles across three rows. Requested zoom remains distinct
from a coarser or partial displayed map. New format-3 snapshots retain CRC32
verification and backup recovery, with global pixel coordinates checked against
the zoom's world bounds.

Actual screen captures and control locations are in
[touchscreen map navigation](MAP_NAVIGATION.md). The published captures use a
public city-center fixture, without saving test positions or images to SD.

## Validation

- Repository checks, browser regressions and the verification/production builds
  passed with the pinned Arduino ESP32 3.3.7 toolchain.
- All 28 map checks passed on the CYD, including actual LVGL pointer events,
  drag preview, fixed overlays, zoom-button touch isolation, all zoom levels,
  recenter/follow behavior, Back/Home and stale render rejection.
- All 13 coverage checks passed, including complete/coarser/partial/malformed
  tiles and removal of the isolated test tree.
- Home, readout, navigation and scrolling smoke regressions passed. Their
  Wi-Fi result includes 11 grouped UI checks.
- Native layout captures reported zero overlapping or clipped controls for
  following/paused demo states and the actual map, in both text sizes.
- A saved 144,056-byte map snapshot had version 3, a 240 x 300 image, valid
  global pixel bounds and an independently verified CRC32 after download.
- Production loaded that snapshot with CRC validation after reboot.
- The GPT partition metadata fingerprint remained unchanged through testing.
  The device reported zero SD read, block-write or metadata-integrity errors.

The verification build's diagnostic/test routes are excluded from production.
Raw device reports, test JSON, private map captures and build logs stay in the
ignored `build/map-overlay-device` folder.

## Hardware and storage

GPS TX remains connected to CYD IO2 at 9600 baud, with GPS RX disconnected.
The receiver is identified as u-blox independently of transmit availability;
receiver configuration controls are unavailable on this receive-only link.
CYD IO21 receives from Heltec TX39; CYD IO14 transmits to Heltec RX38 at
115200 baud. Checks confirmed a fresh GPS fix and responsive Heltec link.

The repaired GPT FAT32 card mounted with verified sector writes and a completed
FAT/mirror check. See [SD integrity](SD_INTEGRITY.md) for protection and limits,
and [the recovery record](SD_CARD_RECOVERY_2026-12-02.md) for the completed,
SHA-256-verified full-card backup on December 3.

The current project files also include the unchanged Fit18 battery/MAX/power
pocket, Fit19 rotated back-hole layout, Fit20 handheld and Fit21 narrow-pocket
concept. See the [enclosure index](../hardware/enclosure/README.md) for their
compatibility and printing notes; the Fit21 concept still needs a matching back.

Production image name:
`dist/s3-lora-interface-map-overlays-v0.1.121-20261203.bin`.
Builds are generated locally and remain outside Git, along with credentials and
the full SD image. Installed firmware reports its version and build provenance
through the authenticated diagnostic report.

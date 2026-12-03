# Touchscreen map navigation

Firmware v0.1.121 gives the map a 240 x 300 pixel canvas below the 20-pixel
status bar, covering 94% of the display before overlays. The previous canvas
was 224 x 136. The usual bottom navigation bar is hidden on Map and returns on
other pages.

Floating controls remain fixed while the image and markers pan:

- **Back** at the upper left returns to the previous page.
- **Z10–Z14** at the upper right shows the requested zoom. Tap it for detailed
  coverage at all five levels.
- **+ / −** on the right change one zoom level; buttons disable at the limits.
- **Home** at the lower left returns to the launcher.
- **Follow on/off** at the bottom tracks the device or keeps the view paused.
- The **location target** at the lower right recenters and enables following.

Every button is at least 44 x 44 pixels. The compact top badge shows the location
source and Following/Paused state. The scale sits above the lower controls.
Partial coverage or a coarser displayed zoom appears as a small warning;
normal complete coverage does not need a permanent banner. Full missing-map,
loading and location notices leave the controls usable.

| Following, normal text | Paused, larger text |
| --- | --- |
| ![CYD map with floating controls](images/map-v121-following.png) | ![CYD map paused with larger text](images/map-v121-paused-readable.png) |

These are actual CYD screen captures using the verification build's public
St. Paul city-center fixture. The demonstration position is not saved.

Zoom selection is saved to preferences after one second without another change
and restored at boot.

Drag the map to explore. The image and its markers move together during the
gesture; on release the new center is calculated in Web Mercator coordinates
and requested from the background renderer. Dragging pauses GPS following.
Follow toggles between keeping the current view and tracking the device again.
My location recenters and enables following. Panning stays paused when visiting
another ordinary page and returning. Opening a node's map still centers that
node; My location returns to the device position.

The fixed layout keeps both zoom and location controls visible while dragging.
A distance scale in feet and miles uses the displayed tile zoom and latitude. The status line
identifies fresh local GPS (at most 30 seconds old), a device/node position, or
a saved location, and shows following/paused state. Missing tiles and unavailable
SD storage have an overlay rather than showing an old view as if it were current.
Missing detailed tiles fall back to an available coarser map while
preserving the requested zoom. Check actual local availability at each level
by tapping the **Z** button; see
[MAP_COVERAGE.md](MAP_COVERAGE.md).
Since v0.1.88, [offline browser maps](WEB_OFFLINE_MAPS.md) use the same SD tiles.

Each explicit view change increments a revision. Render results from an older
revision, a remounted tile source, or an active drag are discarded. Marker
coordinates and the scale use the actual displayed image center/zoom, including
small GPS moves retained by the map pixel cache. Browsing and node views never
replace the persistent device-location map snapshot.

The taller viewport can span two tile columns and three rows. Coverage checks
and fallback account for all six tiles; having just the former four is not
reported as a complete view. The eight-tile PSRAM cache accommodates a full
viewport. Canvas buffers are 144,000 bytes each in PSRAM. New snapshots use
format 3 with CRC32; older image dimensions are re-rendered from tiles, and
their saved location remains available. Snapshot pixel coordinates are checked
against the zoom's world-pixel bounds.

The firmware verification build includes GPS freshness/clock-wrap and zoom-bound
compile-time checks. Its USB `test-map` command exercises the LVGL controls and
layout, all five zooms, pan direction and coordinate limits, scale calculations,
GPS source/freshness, pause/recenter, and stale render rejection. Test coordinates
and zoom choices are temporary and do not update location history or preferences.
The existing `test-ui` and read-only `mapbench` checks remain available.
Verification firmware also exposes these map checks through the authenticated
`/diagnostics/ui-layout` endpoint with `screen=map-tests` or
`screen=coverage-tests`. Production firmware omits the test endpoints.
The `map` screen's `demo` and `paused` capture cases use public St. Paul
city-center coordinates without saving test positions or snapshots.

## Device verification (2026-10-17)

The connected CYD was flashed with the verified v0.1.86 image in its existing
app1 partition. All 20 map checks passed, including actual LVGL pointer events,
drag preview placement, pause/recenter, and rejection of an older queued render.
All ten existing UI checks passed with the Map screen included. The first
gesture test needed an explicit LVGL layout pass before checking preview
coordinates; the final check exercises both movement and release behavior.

The read-only cache benchmark passed all seven phases with identical pixels.
Warm repeat/pan/return took 6370/6744/6384 microseconds and made zero tile-data
SD reads. Device diagnostics recorded zero SD errors, lock timeouts or dropped
log appends, with about 165 KiB internal RAM and 6770 KiB PSRAM free.

Verified artifact: `dist/s3-lora-interface-v0.1.86-verified-20261017.bin`
(1742096 bytes). SHA256:
`33fa466f07dcd9d3ac96e1401f5ccace1a88766c12e5591193b6b2075247221c`.
The pre-flash settings/OTA/partition metadata backup and hardware logs are under
`build/`. The separate map download on H: continued throughout development.

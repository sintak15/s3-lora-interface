#pragma once
#include "../MapCoverage.h"
namespace MapCoverageTests {
static_assert(MapCoverage::count(0x0f) == 4 && MapCoverage::count(0) == 0, "Coverage must count actual readable tiles");
constexpr MapCoverage::Level full{{{}, 4, 1}, 15, 0, true, false};
constexpr MapCoverage::Level partial{{{}, 4, 1}, 1, 0, true, false};
constexpr MapCoverage::Level invalid{{{}, 4, 1}, 0, 1, true, false};
static_assert(full.complete() && partial.center() && !partial.complete() && invalid.invalid() == 1 && !invalid.center(), "Partial and malformed tiles must not be called complete coverage");
constexpr auto tall = MapCoverage::footprintPixels(256, 384, 1, 1, 14, 240, 300);
static_assert(tall.count == 6 && tall.centerMask == 8 && tall.cells[0].y == 0 && tall.cells[5].y == 2, "A 300px map can cover three rows: all six tiles must be checked");
constexpr MapCoverage::Level tallFull{tall, 0x3f, 0, true, false};
constexpr MapCoverage::Level tallMissingRow{tall, 0x0f, 0, true, false};
static_assert(tallFull.complete() && tallMissingRow.center() && !tallMissingRow.complete(), "Four valid tiles cannot cover the expanded six-tile viewport");
constexpr bool tallFallback() {
  MapCoverage::Profile p{}; p.ready = true;
  p.zooms[4] = tallMissingRow; p.zooms[3] = tallFull;
  if (MapCoverage::choose(p, 14) != 13) return false;
  p.zooms[4] = tallFull;
  return MapCoverage::choose(p, 14) == 14;
}
static_assert(tallFallback(), "Prefer complete coarser coverage, then recover requested detail when the third row becomes available");
constexpr auto pole = MapCoverage::footprintPixels(0, 0, 0, 0, 10, 240, 300);
static_assert(pole.count == 1 && pole.centerMask == 1, "Clamp tall viewport at world edge");
constexpr auto rounded = MapCoverage::footprintPixels(256, 384, 0, 1, 14, 240, 300);
static_assert(rounded.centerMask == 4, "Keep the unrounded center tile at a subpixel boundary");
static_assert(MapCoverage::footprintPixels(256, 384, 1, 1, 14, 240, 513).count == 0, "Reject footprints that overflow six mask bits");
} // namespace MapCoverageTests

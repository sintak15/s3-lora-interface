#pragma once
#include <cmath>
#include <stdint.h>

namespace MapCoverage {
constexpr int minZoom = 10, maxZoom = 14, levels = 5;
constexpr unsigned maxCells = 6; // Up to two tile columns and three rows.
constexpr unsigned count(uint8_t mask) {
  unsigned n = 0;
  for (; mask; mask >>= 1) n += mask & 1U;
  return n;
}
struct Cell { int32_t x = 0, y = 0; };
struct Footprint {
  Cell cells[maxCells]{};
  uint8_t count = 0, centerMask = 0;
};
constexpr Footprint footprintPixels(int centerX, int centerY, int centerTileX, int centerTileY, int zoom, int width, int height) {
  Footprint out;
  if (zoom < minZoom || zoom > maxZoom || width <= 0 || width > 256 || height <= 0 || height > 512) return out;
  int worldTiles = 1 << zoom;
  int worldPixels = worldTiles * 256;
  if (centerX < 0 || centerY < 0 || centerX > worldPixels || centerY > worldPixels ||
      centerTileX < 0 || centerTileY < 0 || centerTileX >= worldTiles || centerTileY >= worldTiles) return out;
  int startX = centerX - width / 2, startY = centerY - height / 2;
  int endX = startX + width - 1, endY = startY + height - 1;
  int left = startX < 0 ? 0 : startX / 256, top = startY < 0 ? 0 : startY / 256;
  int right = endX >= worldPixels ? worldTiles - 1 : endX / 256;
  int bottom = endY >= worldPixels ? worldTiles - 1 : endY / 256;
  for (int y = top; y <= bottom; ++y) for (int x = left; x <= right; ++x) {
    if (out.count == maxCells) return {};
    if (x == centerTileX && y == centerTileY) out.centerMask = (uint8_t)(1U << out.count);
    out.cells[out.count++] = {x, y};
  }
  return out;
}
inline Footprint footprint(double centerX, double centerY, int zoom, int width, int height) {
  if (zoom < minZoom || zoom > maxZoom || !std::isfinite(centerX) || !std::isfinite(centerY)) return {};
  int worldPixels = (1 << zoom) * 256;
  centerX = fmax(0.0, fmin(worldPixels - 0.000001, centerX));
  centerY = fmax(0.0, fmin(worldPixels - 0.000001, centerY));
  // The image origin is rounded to a pixel, while the actual center tile uses
  // the unrounded position. Preserve both at subpixel tile boundaries.
  return footprintPixels((int)lround(centerX), (int)lround(centerY), (int)floor(centerX / 256), (int)floor(centerY / 256), zoom, width, height);
}
inline bool same(const Footprint& a, const Footprint& b) {
  if (a.count != b.count || a.centerMask != b.centerMask) return false;
  for (unsigned i = 0; i < a.count; ++i) if (a.cells[i].x != b.cells[i].x || a.cells[i].y != b.cells[i].y) return false;
  return true;
}
struct Level {
  Footprint area;
  uint8_t validMask = 0, invalidMask = 0;
  bool checked = false, readError = false;
  constexpr unsigned available() const { return count(validMask); }
  constexpr unsigned invalid() const { return count(invalidMask); }
  constexpr bool center() const { return checked && !readError && (validMask & area.centerMask); }
  constexpr bool complete() const { return center() && area.count && available() == area.count; }
};
struct Profile {
  Level zooms[levels];
  bool ready = false;
  uint32_t generation = 0, checkedMs = 0;
};
constexpr int choose(const Profile& profile, int requested) {
  if (!profile.ready) return -1;
  requested = requested > maxZoom ? maxZoom : requested;
  for (int z = requested; z >= minZoom; --z) if (profile.zooms[z-minZoom].complete()) return z;
  for (int z = requested; z >= minZoom; --z) if (profile.zooms[z-minZoom].center()) return z;
  return -1;
}
inline const char* status(const Level& level) {
  if (!level.checked) return "Unchecked";
  if (level.readError) return "Read error";
  if (level.complete()) return "Ready";
  if (level.available()) return "Partial";
  return level.invalid() ? "Unreadable" : "Missing";
}
} // namespace MapCoverage

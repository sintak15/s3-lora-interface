#pragma once
#include <stdint.h>
namespace Max17048 {
// Datasheet: VCELL 78.125 uV/LSB, SOC 1/256 percent, CRATE signed 0.208 %/h.
constexpr uint32_t millivolts(uint16_t raw) { return (uint32_t(raw) * 5 + 32) / 64; }
constexpr float socPercent(uint16_t raw) { return raw > 25600 ? 100.0f : raw / 256.0f; }
constexpr int roundedPercent(uint16_t raw) { return int(socPercent(raw) + 0.5f); }
constexpr float ratePercentHr(uint16_t raw) {
  return (raw >= 0x8000 ? int32_t(raw) - 65536 : int32_t(raw)) * 0.208f;
}
}

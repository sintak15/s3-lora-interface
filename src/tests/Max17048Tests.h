#pragma once
#include "../Max17048.h"
static_assert(Max17048::millivolts(0xd200) == 4200, "VCELL: 4.2V reference");
static_assert(Max17048::millivolts(0xb900) == 3700, "VCELL: 3.7V reference");
static_assert(Max17048::socPercent(0x3280) == 50.5f, "Fractional SOC");
static_assert(Max17048::roundedPercent(0x3280) == 51, "Round displayed SOC");
static_assert(Max17048::roundedPercent(0) == 0 && Max17048::roundedPercent(0x6500) == 100, "SOC bounds");
static_assert(Max17048::ratePercentHr(0xfff6) < -2.079f && Max17048::ratePercentHr(0xfff6) > -2.081f, "Signed discharge rate");
static_assert(Max17048::ratePercentHr(10) > 2.079f && Max17048::ratePercentHr(0) == 0, "Positive and idle rate");

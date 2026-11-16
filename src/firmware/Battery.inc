// Internal implementation module; included once by the main sketch.
static unsigned long bytesToWholeKb(uint64_t bytes) {
  return (unsigned long)((bytes + 1023ULL) / 1024ULL);
}

static unsigned long bytesToWholeMb(uint64_t bytes) {
  return (unsigned long)((bytes + (1024ULL * 1024ULL - 1ULL)) / (1024ULL * 1024ULL));
}

static unsigned long heapCapKb(uint32_t caps) {
  return bytesToWholeKb(heap_caps_get_free_size(caps));
}

static unsigned long heapCapLargestKb(uint32_t caps) {
  return bytesToWholeKb(heap_caps_get_largest_free_block(caps));
}

static void recordMapRenderTimingDuration(uint32_t durationMs, bool drewTiles, bool cacheHit) {
  lastMapRenderDurationMs = durationMs;
  if (lastMapRenderDurationMs > maxMapRenderDurationMs) maxMapRenderDurationMs = lastMapRenderDurationMs;
  lastMapRenderFinishedMs = millis();
  mapRenderCount++;
  if (drewTiles) mapRenderDraws++;
  if (cacheHit) mapRenderCacheHits++;
}

static void recordMapRenderTiming(uint32_t startedMs, bool drewTiles, bool cacheHit) {
  recordMapRenderTimingDuration(millis() - startedMs, drewTiles, cacheHit);
}

static const char* i2cKnownDeviceName(uint8_t addr) {
  switch (addr) {
    case TOUCH_ADDR: return "touch";
    case BATTERY_MAX17048_ADDR: return "max17048";
    case CYD_AUDIO_CODEC_ADDR: return "codec";
    default: return nullptr;
  }
}

static size_t scanI2cPair(uint8_t sda, uint8_t scl, char* out, size_t outSize) {
  if (!out || outSize == 0) return 0;
  out[0] = '\0';

  Wire.end();
  delay(2);
  Wire.begin(sda, scl, 100000);
  Wire.setClock(100000);
  delay(2);

  uint8_t found[32];
  size_t foundCount = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0 && foundCount < sizeof(found)) {
      found[foundCount++] = addr;
    }
  }

  Wire.end();
  delay(2);
  Wire.begin(TOUCH_SDA, TOUCH_SCL, 100000);
  Wire.setClock(100000);
  delay(2);

  size_t used = 0;
  used += snprintf(out + used, outSize - used, "SDA %u / SCL %u: ", sda, scl);
  if (foundCount == 0) {
    used += snprintf(out + used, outSize > used ? outSize - used : 0, "no devices found");
    return foundCount;
  }

  for (size_t i = 0; i < foundCount && used < outSize - 1; i++) {
    const char* name = i2cKnownDeviceName(found[i]);
    if (i) used += snprintf(out + used, outSize - used, ", ");
    if (name) used += snprintf(out + used, outSize - used, "0x%02X(%s)", found[i], name);
    else used += snprintf(out + used, outSize - used, "0x%02X", found[i]);
  }
  return foundCount;
}

static String buildI2cProbeJson() {
  char docs[256];
  char swapped[256];
  size_t docsFound = scanI2cPair(TOUCH_SDA, TOUCH_SCL, docs, sizeof(docs));
  size_t swappedFound = scanI2cPair(TOUCH_SCL, TOUCH_SDA, swapped, sizeof(swapped));

  snprintf(i2cProbeSummary, sizeof(i2cProbeSummary),
           "Docs map %s, swapped map %s.",
           docsFound ? "answers" : "does not answer",
           swappedFound ? "answers" : "does not answer");
  snprintf(i2cProbeDetails, sizeof(i2cProbeDetails),
           "%s\n%s\nExpect touch=0x38, codec=0x18, fuel gauge=0x36 on the correct map.",
           docs, swapped);

  String json;
  json.reserve(700);
  json = "{";
  json += "\"summary\":\"" + jsonEscape(i2cProbeSummary) + "\",";
  json += "\"details\":\"" + jsonEscape(i2cProbeDetails) + "\",";
  json += "\"runs\":[";
  json += "{\"label\":\"docs\",\"" "sda\":" + String(TOUCH_SDA) + ",\"scl\":" + String(TOUCH_SCL) + ",\"found\":" + String(docsFound) + ",\"text\":\"" + jsonEscape(docs) + "\"},";
  json += "{\"label\":\"swapped\",\"sda\":" + String(TOUCH_SCL) + ",\"scl\":" + String(TOUCH_SDA) + ",\"found\":" + String(swappedFound) + ",\"text\":\"" + jsonEscape(swapped) + "\"}";
  json += "]}";
  return json;
}

// No charger-status hardware is installed.
static const char* batteryChargingStatus = "unknown";
static constexpr bool batteryChargeStatusValid = false;
static constexpr bool batteryActivelyCharging = false;

static const char* batteryAlertLabel() {
  if (!localBattery.voltageValid) return "unavailable";
  if (localBattery.batteryCritical) return "critical";
  if (localBattery.batteryLow) return "low";
  return "ok";
}

static void updateBatteryVoltage(uint32_t mv, bool valid, uint32_t now) {
  // Reject implausible readings before updating the estimate.
  localBattery.voltageValid = valid;
  localBattery.gaugeSocReliable = false;
  localBattery.chargeRateValid = false;
  localBattery.charging = batteryActivelyCharging;
  batteryRuntime.pause();
  if (!valid) {
    ++localBattery.readErrors;
    localBattery.batteryMv = localBattery.rawPackMv = localBattery.filteredPackMv = 0;
    localBattery.percent = localBattery.gaugePercent = -1;
    localBattery.gaugeSoc = -1.0f;
    localBattery.rawMv = 0;
    localBattery.sampleCount = 0;
    localBattery.lowVoltageSinceMs = localBattery.criticalVoltageSinceMs = 0;
    localBattery.batteryLow = localBattery.batteryCritical = false;
    strlcpy(localBattery.powerState, "Battery: Unavailable", sizeof(localBattery.powerState));
    return;
  }
  localBattery.rawPackMv = localBattery.rawMv = mv;
  localBattery.filteredPackMv = localBattery.sampleCount ? (localBattery.filteredPackMv * 7 + mv) / 8 : mv;
  ++localBattery.sampleCount;
  localBattery.batteryMv = localBattery.filteredPackMv;
  localBattery.lastGaugeMs = now;
  localBattery.percent = -1;
  localBattery.gaugePercent = localBattery.percent;
  localBattery.gaugeSoc = localBattery.percent;
  // Require sustained low voltage before raising an alert.
  if (localBattery.batteryMv <= 3650) {
    if (!localBattery.lowVoltageSinceMs) localBattery.lowVoltageSinceMs = now;
  } else localBattery.lowVoltageSinceMs = 0;
  if (localBattery.batteryMv <= 3500) {
    if (!localBattery.criticalVoltageSinceMs) localBattery.criticalVoltageSinceMs = now;
  } else localBattery.criticalVoltageSinceMs = 0;
  localBattery.batteryLow = localBattery.lowVoltageSinceMs && now - localBattery.lowVoltageSinceMs >= 30000;
  localBattery.batteryCritical = localBattery.criticalVoltageSinceMs && now - localBattery.criticalVoltageSinceMs >= 30000;
  strlcpy(localBattery.percentSource, "MAX17048 ModelGauge", sizeof(localBattery.percentSource));
  strlcpy(localBattery.powerState, "Battery: Fuel gauge", sizeof(localBattery.powerState));
}

// Keep absent auxiliary measurements unavailable for API compatibility.
struct AuxiliaryAnalogStats {
  bool boostValid = false, lightValid = false;
  uint32_t boostMv = 0, lightMv = 0, errors = 0;
  uint8_t lightPercent = 0;
};
static AuxiliaryAnalogStats auxiliaryAnalog;

static bool readFuelGaugeRegister(uint8_t reg, uint16_t& value) {
  Wire.beginTransmission(BATTERY_MAX17048_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)BATTERY_MAX17048_ADDR, (uint8_t)2) != 2) return false;
  value = (uint16_t)Wire.read() << 8;
  value |= (uint8_t)Wire.read();
  return true;
}

// Read only: do not reset or quick-start a gauge that remains battery-powered
// when the K button switches the CYD off. Retry missing hardware each second.
static void sampleLocalBattery() {
  uint32_t now = millis();
  if (localBattery.lastSampleMs && uint32_t(now - localBattery.lastSampleMs) < 1000) return;
  localBattery.lastSampleMs = now;
  ++localBattery.readAttempts;
  uint16_t version = 0, vcell = 0, soc = 0, crate = 0;
  bool ok = readFuelGaugeRegister(0x08, version) && version != 0 && version != 0xffff &&
            readFuelGaugeRegister(0x02, vcell) && readFuelGaugeRegister(0x04, soc);
  uint32_t mv = Max17048::millivolts(vcell);
  ok = ok && BatteryVoltage::valid(mv) && soc != 0xffff;
  updateBatteryVoltage(mv, ok, now);
  localBattery.gaugeVersion = ok ? version : 0;
  localBattery.rawVcell = ok ? vcell : 0;
  localBattery.rawGaugeSoc = ok ? soc : 0;
  localBattery.rawCrate = 0;
  localBattery.chargeRatePercentHr = 0;
  if (!ok) return;
  localBattery.gaugeSocReliable = true;
  localBattery.gaugeSoc = Max17048::socPercent(soc);
  localBattery.percent = localBattery.gaugePercent = Max17048::roundedPercent(soc);
  localBattery.chargeRateValid = readFuelGaugeRegister(0x16, crate);
  if (localBattery.chargeRateValid) {
    localBattery.rawCrate = crate;
    localBattery.chargeRatePercentHr = Max17048::ratePercentHr(crate);
  }
}

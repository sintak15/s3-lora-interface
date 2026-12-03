// Internal implementation module; included once by the main sketch.
static void initSdMutex() {
  if (!sdMutex) {
    sdMutex = xSemaphoreCreateRecursiveMutex();
    Serial.printf("[sd] mutex %s\n", sdMutex ? "ready" : "failed");
  }
}

static bool lockSd(uint32_t timeoutMs) {
  if (!sdMutex) return false;
  if (xSemaphoreTakeRecursive(sdMutex, pdMS_TO_TICKS(timeoutMs)) == pdTRUE) return true;
  if (timeoutMs != 0) {
    sdLockTimeouts++;
    strlcpy(sdStorage.status, "busy", sizeof(sdStorage.status));
  }
  return false;
}

static void unlockSd() {
  if (sdMutex) xSemaphoreGiveRecursive(sdMutex);
}

struct SdLock {
  bool locked;
  explicit SdLock(uint32_t timeoutMs = 2000) : locked(lockSd(timeoutMs)) {}
  ~SdLock() {
    if (locked) unlockSd();
  }
  explicit operator bool() const {
    return locked;
  }
};

#include "GptStorage.inc"
#include "../RecoverableFile.h"

static bool sdWritesAllowed() {
  return sdStorage.available && !sdStorage.writeProtected;
}

static const char* sdStatusText() {
  return sdStorage.writeProtected ? "read-only: SD integrity fault" : sdStorage.status;
}

// Called with SdLock held. Never keep writing after an uncertain file commit.
static void latchSdFileFault() {
  sdStorage.writeProtected = true;
  sdStorage.writeErrors++;
  strlcpy(sdStorage.integrityStatus, "file verification failed", sizeof(sdStorage.integrityStatus));
  if (GptStorage::mounted) {
    GptStorage::volume.health.latch(SdIntegrity::Fault::Snapshot, UINT32_MAX);
    GptStorage::reportFault();
  }
}

static bool verifySdFile(const char* path, size_t expectedBytes, uint32_t expectedCrc) {
  File check = sdCardFilesystem().open(path, FILE_READ);
  if (!check || check.isDirectory() || check.size() != expectedBytes) { if (check) check.close(); return false; }
  uint8_t buffer[512]; uint32_t crc = 0xffffffffU;
  for (size_t offset = 0; offset < expectedBytes;) {
    const size_t count = min(sizeof(buffer), expectedBytes - offset);
    if (check.read(buffer, count) != count) { check.close(); return false; }
    crc = SdGpt::crcUpdate(crc, buffer, count); offset += count;
  }
  check.close();
  return (crc ^ 0xffffffffU) == expectedCrc;
}

// A short-lived append with explicit synchronization and full tail readback.
// Instantiate and destroy only while holding SdLock, including error paths.
class SdVerifiedAppend {
  const char* path_;
  File file_;
  size_t start_ = 0, appended_ = 0;
  uint32_t crc_ = 0xffffffffU;
  bool good_ = true, closed_ = false;
 public:
  explicit SdVerifiedAppend(const char* path) : path_(path) {
    if (sdWritesAllowed()) file_ = sdCardFilesystem().open(path, FILE_APPEND);
    if (file_) start_ = file_.size();
    else { good_ = false; if (sdWritesAllowed()) latchSdFileFault(); }
  }
  SdVerifiedAppend(const SdVerifiedAppend&) = delete;
  SdVerifiedAppend& operator=(const SdVerifiedAppend&) = delete;
  ~SdVerifiedAppend() { close(); }
  explicit operator bool() const { return good_ && !closed_ && bool(file_); }
  size_t size() { return file_.size(); }
  size_t print(const char* text) {
    if (!good_ || closed_ || !sdWritesAllowed()) { good_ = false; return 0; }
    const size_t length = strlen(text);
    const size_t written = file_.write((const uint8_t*)text, length);
    crc_ = SdGpt::crcUpdate(crc_, (const uint8_t*)text, length); appended_ += length;
    if (written != length) good_ = false;
    return written;
  }
  bool close() {
    if (closed_) return good_;
    closed_ = true;
    if (!file_) return false;
    file_.flush(); file_.close();
    good_ = good_ && sdWritesAllowed();
    if (good_) {
      File check = sdCardFilesystem().open(path_, FILE_READ);
      good_ = check && check.size() == start_ + appended_ && check.seek(start_);
      uint8_t buffer[128]; uint32_t actual = 0xffffffffU;
      for (size_t offset = 0; good_ && offset < appended_;) {
        const size_t count = min(sizeof(buffer), appended_ - offset);
        good_ = check.read(buffer, count) == count;
        if (good_) actual = SdGpt::crcUpdate(actual, buffer, count);
        offset += count;
      }
      if (check) check.close();
      good_ = good_ && actual == crc_;
    }
    if (!good_) latchSdFileFault();
    return good_;
  }
};

struct SdSnapshotStore {
  String current, temporary, backup;
  bool currentExists() const { return sdCardFilesystem().exists(current); }
  bool backupExists() const { return sdCardFilesystem().exists(backup); }
  bool temporaryExists() const { return sdCardFilesystem().exists(temporary); }
  bool removeBackup() { return !sdCardFilesystem().exists(backup) || sdCardFilesystem().remove(backup); }
  bool archiveCurrent() { return sdCardFilesystem().rename(current, backup); }
  bool promoteTemporary() { return sdCardFilesystem().rename(temporary, current); }
  bool restoreBackup() { return sdCardFilesystem().rename(backup, current); }
  bool recoverTemporary() { return sdCardFilesystem().rename(temporary, current); }
};

// The caller holds SdLock. Original file formats remain usable by PC tools.
// CRC is verified after close and once more after promotion. Keep .bak on success.
static bool saveSdSnapshot(const char* path, const uint8_t* head, size_t headBytes,
                           const uint8_t* body = nullptr, size_t bodyBytes = 0) {
  if (!sdWritesAllowed() || !path || !head || (bodyBytes && !body)) return false;
  SdSnapshotStore store{String(path), String(path) + ".tmp", String(path) + ".bak"};
  if (sdDownloadPathActive(path) || sdDownloadPathActive(store.temporary.c_str()) || sdDownloadPathActive(store.backup.c_str()) || usbSdExportActive()) return false;
  if (!RecoverableFile::prepare(store)) { latchSdFileFault(); return false; }
  uint32_t crc = SdGpt::crcUpdate(0xffffffffU, head, headBytes);
  if (bodyBytes) crc = SdGpt::crcUpdate(crc, body, bodyBytes);
  crc ^= 0xffffffffU;
  File file = sdCardFilesystem().open(store.temporary, FILE_WRITE);
  if (!file) { latchSdFileFault(); return false; }
  bool ok = file.write(head, headBytes) == headBytes;
  for (size_t offset = 0; ok && offset < bodyBytes;) {
    const size_t count = min(size_t(4096), bodyBytes - offset);
    ok = file.write(body + offset, count) == count; offset += count;
  }
  file.flush(); file.close();
  ok = ok && sdWritesAllowed() && verifySdFile(store.temporary.c_str(), headBytes + bodyBytes, crc);
  if (ok) ok = RecoverableFile::promote(store);
  if (ok) ok = sdWritesAllowed() && verifySdFile(path, headBytes + bodyBytes, crc);
  if (!ok) { latchSdFileFault(); return false; }
  sdStorage.snapshotVerified++; sdStorage.writes++;
  return true;
}

static bool writeSdLineNow(const char* path, const char* line);

static UBaseType_t sdAppendQueueWaiting() {
  return sdAppendQueue ? uxQueueMessagesWaiting(sdAppendQueue) : 0;
}

static void sdAppendTask(void*) {
  SdAppendItem item;
  for (;;) {
    if (xQueueReceive(sdAppendQueue, &item, portMAX_DELAY) == pdTRUE) {
      if (writeSdLineNow(item.path, item.line)) {
        sdAppendWritten++;
      } else {
        sdAppendDropped++;
      }
    }
  }
}

static void initSdAppendWorker() {
  if (!sdAppendQueue) {
    sdAppendQueue = xQueueCreate(SD_APPEND_QUEUE_DEPTH, sizeof(SdAppendItem));
    Serial.printf("[sd] append queue %s depth=%u item=%u\n",
                  sdAppendQueue ? "ready" : "failed",
                  (unsigned)SD_APPEND_QUEUE_DEPTH,
                  (unsigned)sizeof(SdAppendItem));
  }
  if (sdAppendQueue && !sdAppendTaskHandle) {
    BaseType_t ok = xTaskCreatePinnedToCore(sdAppendTask, "sdAppend", 6144, nullptr, 1, &sdAppendTaskHandle, 0);
    Serial.printf("[sd] append worker %s\n", ok == pdPASS ? "started" : "failed");
    if (ok != pdPASS) {
      sdAppendTaskHandle = nullptr;
      vQueueDelete(sdAppendQueue);
      sdAppendQueue = nullptr;
    }
  }
}

static void initMapRenderWorker() {
  if (!mapRenderResultQueue) {
    mapRenderResultQueue = xQueueCreate(1, sizeof(MapRenderResult));
    Serial.printf("[map] result queue %s\n", mapRenderResultQueue ? "ready" : "failed");
  }
}

static size_t loadSdTextTail(const char* path, char* buffer, size_t bufferSize) {
  SdLock lock;
  if (!lock) return 0;
  if (!sdStorage.available || !path || !buffer || bufferSize == 0 || !sdCardFilesystem().exists(path)) return 0;
  File file = sdCardFilesystem().open(path, FILE_READ);
  if (!file) return 0;
  size_t fileSize = file.size();
  size_t maxRead = bufferSize - 1;
  size_t start = fileSize > maxRead ? fileSize - maxRead : 0;
  if (start > 0) file.seek(start);
  size_t bytesRead = file.read((uint8_t*)buffer, min(maxRead, fileSize - start));
  file.close();
  buffer[bytesRead] = '\0';

  if (start > 0) {
    char* firstNewline = strchr(buffer, '\n');
    if (firstNewline && firstNewline[1]) {
      memmove(buffer, firstNewline + 1, strlen(firstNewline + 1) + 1);
    }
  }
  return strlen(buffer);
}

static bool chatLineLooksValid(const char* line) {
  if (!line) return false;
  while (*line == '\r' || *line == '\n' || *line == ' ') line++;
  if (!*line) return false;
  const char* newline = strchr(line, '\n');
  size_t lineLen = newline ? (size_t)(newline - line) : strlen(line);
  if (line[0] == '[' && strstr(line, "] [")) return true;
  if (lineLen < 8) return false;
  bool hasText = false;
  size_t printable = 0;
  for (size_t i = 0; i < lineLen && i < 160; i++) {
    unsigned char c = (unsigned char)line[i];
    if (c >= 0x20 && c < 0x7F) printable++;
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) hasText = true;
  }
  return hasText && printable >= min<size_t>(lineLen, 8);
}

static void sanitizeChatLog(char* buffer) {
  if (!buffer || !buffer[0]) return;
  char* line = buffer;
  while (line && line[0]) {
    while (*line == '\r' || *line == '\n') line++;
    if (chatLineLooksValid(line)) {
      if (line != buffer) memmove(buffer, line, strlen(line) + 1);
      return;
    }
    line = strchr(line, '\n');
    if (line) line++;
  }
  buffer[0] = '\0';
}

static void loadChatLogsFromSd() {
  publicChatLog[0] = '\0';
  familyChatLog[0] = '\0';
  directChatLog[0] = '\0';
  loadSdTextTail(SD_PUBLIC_CHAT_PATH, publicChatLog, CHAT_SIZE);
  loadSdTextTail(SD_SECONDARY_CHAT_PATH, familyChatLog, CHAT_SIZE);
  if (!familyChatLog[0]) loadSdTextTail(SD_LEGACY_SECONDARY_CHAT_PATH, familyChatLog, CHAT_SIZE);
  loadSdTextTail(SD_DIRECT_CHAT_PATH, directChatLog, CHAT_SIZE);
  sanitizeChatLog(publicChatLog);
  sanitizeChatLog(familyChatLog);
  sanitizeChatLog(directChatLog);
  publicChatHistoryBytes = strlen(publicChatLog);
  familyChatHistoryBytes = strlen(familyChatLog);
  directChatHistoryBytes = strlen(directChatLog);
  chatHistoryLoadedFromSd = publicChatHistoryBytes || familyChatHistoryBytes || directChatHistoryBytes;
  char line[112];
  snprintf(line, sizeof(line), "[sd] chat history loaded public=%u secondary=%u direct=%u\n",
           (unsigned)publicChatHistoryBytes,
           (unsigned)familyChatHistoryBytes,
           (unsigned)directChatHistoryBytes);
  appendLine(eventLog, LOG_SIZE, line);
  refreshChatViews();
}

static bool writeSdLineNow(const char* path, const char* line) {
  SdLock lock;
  if (!lock) {
    sdStorage.writeErrors++;
    return false;
  }
  if (!sdWritesAllowed() || !path || !line) return false;
  if (sdDownloadPathActive(path) || usbSdExportActive()) return false;
  SdVerifiedAppend file(path);
  if (!file) {
    return false;
  }
  size_t len = strlen(line);
  bool ok = file.print(line) == len;
  const bool closed = file.close();
  ok = ok && closed;
  if (ok) {
    sdStorage.writes++;
    strlcpy(sdStorage.status, "logging", sizeof(sdStorage.status));
  }
  return ok;
}

static bool appendSdLine(const char* path, const char* line) {
  if (!sdWritesAllowed() || !path || !line) return false;

  if (sdAppendQueue && sdAppendTaskHandle) {
    SdAppendItem item = {};
    strlcpy(item.path, path, sizeof(item.path));
    size_t lineLen = strlcpy(item.line, line, sizeof(item.line));
    if (lineLen >= sizeof(item.line)) {
      sdAppendTruncated++;
      item.line[sizeof(item.line) - 2] = '\n';
      item.line[sizeof(item.line) - 1] = '\0';
    }
    if (xQueueSend(sdAppendQueue, &item, 0) == pdTRUE) {
      sdAppendQueued++;
      strlcpy(sdStorage.status, "queued", sizeof(sdStorage.status));
      return true;
    }
  }

  sdAppendFallbacks++;
  bool ok = writeSdLineNow(path, line);
  if (!ok) sdAppendDropped++;
  return ok;
}

#include <driver/sdmmc_host.h>
#include <sdmmc_cmd.h>

// Runs only after every filesystem mount failed. Reads boot sectors without
// mounting or writing the card, so a socket error can be distinguished from
// an unsupported partition table/filesystem.
static void probeUnmountedSdCard() {
  sdmmc_host_t host = SDMMC_HOST_DEFAULT();
  host.flags = SDMMC_HOST_FLAG_1BIT; host.slot = SDMMC_HOST_SLOT_1; host.max_freq_khz = 400;
  sdmmc_slot_config_t slot = SDMMC_SLOT_CONFIG_DEFAULT();
  slot.clk = (gpio_num_t)SD_CLK_PIN; slot.cmd = (gpio_num_t)SD_CMD_PIN; slot.d0 = (gpio_num_t)SD_D0_PIN; slot.width = 1;
  sdmmc_card_t card = {};
  const char* stage = "host init";
  esp_err_t result = sdmmc_host_init();
  const bool hostReady = result == ESP_OK;
  if (result == ESP_OK) { stage = "slot init"; result = sdmmc_host_init_slot(host.slot, &slot); }
  if (result == ESP_OK) { stage = "card init"; result = sdmmc_card_init(&host, &card); }
  uint8_t* sector = nullptr;
  if (result == ESP_OK) {
    stage = "sector size";
    if (card.csd.sector_size != 512) result = ESP_ERR_NOT_SUPPORTED;
    else { sector = (uint8_t*)heap_caps_malloc(512, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL); if (!sector) result = ESP_ERR_NO_MEM; }
  }
  if (result == ESP_OK) { stage = "boot read"; result = sdmmc_read_sectors(&card, sector, 0, 1); }
  if (result == ESP_OK) {
    sdStorage.rawReadable = true;
    auto le32 = [](const uint8_t* b) { return uint32_t(b[0]) | (uint32_t(b[1]) << 8) | (uint32_t(b[2]) << 16) | (uint32_t(b[3]) << 24); };
    bool boot = memcmp(sector + 82, "FAT32   ", 8) == 0 || memcmp(sector + 3, "EXFAT   ", 8) == 0;
    if (!boot && sector[510] == 0x55 && sector[511] == 0xaa) {
      for (unsigned i = 0; i < 4; ++i) {
        const uint8_t* entry = sector + 446 + i * 16;
        if (!entry[4]) continue;
        if (entry[4] == 0xee) { strlcpy(sdStorage.probe, "GPT/protective partition table detected", sizeof(sdStorage.probe)); break; }
        uint32_t start = le32(entry + 8);
        if (!start || start >= card.csd.capacity) { strlcpy(sdStorage.probe, "Readable card; invalid partition start", sizeof(sdStorage.probe)); break; }
        stage = "partition boot read"; result = sdmmc_read_sectors(&card, sector, start, 1); boot = result == ESP_OK;
        break;
      }
    }
    if (boot) {
      if (memcmp(sector + 3, "EXFAT   ", 8) == 0) strlcpy(sdStorage.probe, "exFAT filesystem detected; FAT32 required", sizeof(sdStorage.probe));
      else if (memcmp(sector + 82, "FAT32   ", 8) == 0) snprintf(sdStorage.probe, sizeof(sdStorage.probe), "FAT32 boot readable: sector=%u bytes, cluster=%u sectors", unsigned(sector[11] | (sector[12] << 8)), unsigned(sector[13]));
      else strlcpy(sdStorage.probe, "Card readable; partition boot is not identified as FAT32", sizeof(sdStorage.probe));
    } else if (strcmp(sdStorage.probe, "not checked") == 0) strlcpy(sdStorage.probe, "Card readable; no FAT32 boot or partition identified", sizeof(sdStorage.probe));
  }
  sdStorage.probeError = result;
  if (result != ESP_OK) snprintf(sdStorage.probe, sizeof(sdStorage.probe), "%s: %s (0x%x)", stage, esp_err_to_name(result), unsigned(result));
  if (sector) heap_caps_free(sector);
  if (hostReady) sdmmc_host_deinit();
  Serial.printf("[sd] read-only probe: %s\n", sdStorage.probe);
}

static void initSdStorage() {
  batteryCycle.pathsReady = false;
  sdStorage.busWidth = 0;
  sdStorage.frequencyKhz = 0;
  sdStorage.mountAttempts = 0;
  sdStorage.rawReadable = false;
  sdStorage.probeError = 0;
  strlcpy(sdStorage.probe, "not checked", sizeof(sdStorage.probe));
  SdLock lock(5000);
  if (!lock) {
    sdStorage.available = false;
    strlcpy(sdStorage.status, "mount busy", sizeof(sdStorage.status));
    Serial.println("[sd] mount skipped: busy");
    return;
  }
  mapStorageGeneration.fetch_add(1);
  sdStorage.available = false;
  sdStorage.writeProtected = false;
  strlcpy(sdStorage.integrityStatus, "file verification; native SD driver", sizeof(sdStorage.integrityStatus));
  closeEmojiAssets();
  GptStorage::end();
  GptStorage::volume = {};
  mapTileCacheResident.store(0);
  mapCanvasCached = false;
  mapRenderPending = true;
  lastMapUiRefreshMs = 0;
  mapTileRootFound = false;
  strlcpy(mapTileRoot, DEFAULT_MAP_TILE_ROOT, sizeof(mapTileRoot));
  Serial.printf("[sd] setPins clk=%d cmd=%d d0=%d d1=%d d2=%d d3=%d oneBit=%s freq=%d\n",
                SD_CLK_PIN, SD_CMD_PIN, SD_D0_PIN, SD_D1_PIN, SD_D2_PIN, SD_D3_PIN,
                SD_MMC_ONE_BIT ? "true" : "false", SD_MMC_FREQ);
  struct MountMode { bool oneBit; int frequency; };
  constexpr int slowFrequency = SD_MMC_FREQ < 10000 ? SD_MMC_FREQ : 10000;
  const MountMode modes[] = {{SD_MMC_ONE_BIT, SD_MMC_FREQ},
                            {SD_MMC_ONE_BIT, slowFrequency}, {true, slowFrequency}, {true, 400}};
  bool mounted = false, pinsConfigured = false;
  for (unsigned i = 0; i < sizeof(modes) / sizeof(modes[0]); ++i) {
    bool duplicate = false;
    for (unsigned j = 0; j < i; ++j) if (modes[i].oneBit == modes[j].oneBit && modes[i].frequency == modes[j].frequency) duplicate = true;
    if (duplicate) continue;
    SD_MMC.end();
    bool pinsOk = modes[i].oneBit
                    ? SD_MMC.setPins(SD_CLK_PIN, SD_CMD_PIN, SD_D0_PIN)
                    : SD_MMC.setPins(SD_CLK_PIN, SD_CMD_PIN, SD_D0_PIN, SD_D1_PIN, SD_D2_PIN, SD_D3_PIN);
    ++sdStorage.mountAttempts;
    Serial.printf("[sd] mount attempt %u: %u-bit %d kHz pins=%s\n", sdStorage.mountAttempts,
                  modes[i].oneBit ? 1U : 4U, modes[i].frequency, pinsOk ? "ok" : "failed");
    if (!pinsOk) continue;
    pinsConfigured = true;
    // Preserve the filesystem on every attempt, including fallback modes.
    if (SD_MMC.begin("/sdcard", modes[i].oneBit, false, modes[i].frequency)) {
      sdStorage.busWidth = modes[i].oneBit ? 1 : 4;
      sdStorage.frequencyKhz = modes[i].frequency;
      mounted = true;
      break;
    }
  }
  if (!mounted) {
    probeUnmountedSdCard();
    if (sdStorage.rawReadable && strstr(sdStorage.probe, "GPT/protective")) {
      for (const auto& mode : modes) {
        ++sdStorage.mountAttempts;
        if (GptStorage::begin(mode.oneBit, mode.frequency, sdStorage.probe, sizeof(sdStorage.probe))) {
          sdStorage.busWidth = mode.oneBit ? 1 : 4; sdStorage.frequencyKhz = mode.frequency; mounted = true; break;
        }
      }
    }
  }
  if (!mounted) {
    sdStorage.available = false;
    sdStorage.cardSizeBytes = 0;
    sdStorage.totalBytes = 0;
    sdStorage.usedBytes = 0;
    strlcpy(sdStorage.cardType, "none", sizeof(sdStorage.cardType));
    snprintf(sdStorage.status, sizeof(sdStorage.status), "%s after %u attempts",
             pinsConfigured ? "mount failed" : "pin setup failed", sdStorage.mountAttempts);
    Serial.printf("[sd] %s\n", sdStorage.status);
    return;
  }

  uint8_t cardType = GptStorage::mounted ? CARD_SDHC : SD_MMC.cardType();
  if (cardType == CARD_NONE) {
    sdStorage.available = false;
    sdStorage.cardSizeBytes = 0;
    sdStorage.totalBytes = 0;
    sdStorage.usedBytes = 0;
    strlcpy(sdStorage.cardType, "none", sizeof(sdStorage.cardType));
    strlcpy(sdStorage.status, "card none", sizeof(sdStorage.status));
    Serial.println("[sd] card type none");
    SD_MMC.end();
    return;
  }

  if (cardType == CARD_MMC) strlcpy(sdStorage.cardType, "MMC", sizeof(sdStorage.cardType));
  else if (cardType == CARD_SD) strlcpy(sdStorage.cardType, "SDSC", sizeof(sdStorage.cardType));
  else if (cardType == CARD_SDHC) strlcpy(sdStorage.cardType, "SDHC", sizeof(sdStorage.cardType));
  else strlcpy(sdStorage.cardType, "unknown", sizeof(sdStorage.cardType));

  sdStorage.available = true;
  sdStorage.cardSizeBytes = GptStorage::mounted ? uint64_t(GptStorage::card.csd.capacity) * 512 : SD_MMC.cardSize();
  sdStorage.totalBytes = GptStorage::mounted ? GptStorage::totalBytes() : SD_MMC.totalBytes();
  if (sdStorage.totalBytes == 0) sdStorage.totalBytes = sdStorage.cardSizeBytes;
  sdStorage.usedBytes = GptStorage::mounted ? GptStorage::usedBytes() : SD_MMC.usedBytes();
  strlcpy(sdStorage.status, GptStorage::mounted ? "mounted (GPT FAT32)" : "mounted", sizeof(sdStorage.status));
  if (GptStorage::mounted) {
    strlcpy(sdStorage.integrityStatus, "FAT checked; writes verified", sizeof(sdStorage.integrityStatus));
    GptStorage::reportFault();
  }
  Serial.printf("[sd] mounted type=%s card=%llu total=%llu used=%llu\n",
                sdStorage.cardType,
                (unsigned long long)sdStorage.cardSizeBytes,
                (unsigned long long)sdStorage.totalBytes,
                (unsigned long long)sdStorage.usedBytes);
  if (sdWritesAllowed() && !sdCardFilesystem().exists(SD_DIR)) sdCardFilesystem().mkdir(SD_DIR);
  if (sdWritesAllowed() && !sdCardFilesystem().exists(SD_POSITIONS_PATH)) {
    appendSdLine(SD_POSITIONS_PATH, "uptime_ms,node,name,source,lat,lon,alt_m\n");
  }
  detectMapTileRoot(true);
  loadChatLogsFromSd();
  loadMapCacheFromSd();
}

static void refreshSdUsage() {
  if (!sdStorage.available) return;
  // Some ESP32-S3 SD_MMC/card combinations can block inside usedBytes() after
  // files have been opened. Keep the mount-time usage values so UI refreshes
  // and diagnostics cannot stall the display loop.
}

static void buildTileRootPath(const char* root, int zoom, char* path, size_t pathSize) {
  if (!path || pathSize == 0) return;
  if (!root || !root[0] || strcmp(root, "/") == 0) snprintf(path, pathSize, "/%d", zoom);
  else snprintf(path, pathSize, "%s/%d", root, zoom);
}

static void buildTilePath(const char* root, int zoom, long x, long y, char* path, size_t pathSize) {
  if (!path || pathSize == 0) return;
  if (!root || !root[0] || strcmp(root, "/") == 0) snprintf(path, pathSize, "/%d/%ld/%ld.rgb565", zoom, x, y);
  else snprintf(path, pathSize, "%s/%d/%ld/%ld.rgb565", root, zoom, x, y);
}

static uint8_t scoreMapTileRoot(const char* root) {
  SdLock lock;
  if (!lock) return 0;
  if (!sdStorage.available || !root || !root[0]) return 0;
  uint8_t score = 0;
  for (int zoom = MAP_TILE_MIN_ZOOM; zoom <= MAP_TILE_MAX_ZOOM; zoom++) {
    char zoomPath[64];
    buildTileRootPath(root, zoom, zoomPath, sizeof(zoomPath));
    if (!sdCardFilesystem().exists(zoomPath)) continue;
    File zoomDir = sdCardFilesystem().open(zoomPath);
    if (!zoomDir || !zoomDir.isDirectory()) {
      if (zoomDir) zoomDir.close();
      continue;
    }
    score += 10;
    File child = zoomDir.openNextFile();
    while (child) {
      bool hasChildDir = child.isDirectory();
      child.close();
      if (hasChildDir) {
        score += 2;
        break;
      }
      child = zoomDir.openNextFile();
    }
    zoomDir.close();
  }
  return score;
}

static void detectMapTileRoot(bool logResult) {
  SdLock lock;
  mapStorageGeneration.fetch_add(1);
  mapTileCacheResident.store(0);
  mapCanvasCached = false;
  mapRenderPending = true;
  lastMapUiRefreshMs = 0;
  if (!lock) {
    mapTileRootFound = false;
    strlcpy(mapTileRoot, DEFAULT_MAP_TILE_ROOT, sizeof(mapTileRoot));
    if (logResult) Serial.println("[tiles] root scan skipped: SD busy");
    return;
  }
  static const char* candidates[] = {
    "/s3-lora/tiles",
    "/tiles",
    "/map_tiles",
    "/maps",
    "/maps/tiles",
    "/s3-lora/s3-lora/tiles",
    "/sdcard/s3-lora/tiles",
    "/"
  };
  uint8_t bestScore = 0;
  const char* bestRoot = DEFAULT_MAP_TILE_ROOT;
  for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
    uint8_t score = scoreMapTileRoot(candidates[i]);
    if (score > bestScore) {
      bestScore = score;
      bestRoot = candidates[i];
    }
  }
  strlcpy(mapTileRoot, bestRoot, sizeof(mapTileRoot));
  mapTileRootFound = bestScore > 0;
  if (logResult) {
    Serial.printf("[tiles] selectedRoot=%s found=%s score=%u\n",
                  mapTileRoot,
                  mapTileRootFound ? "true" : "false",
                  (unsigned)bestScore);
  }
}

static void printMapTileRootCandidates() {
  SdLock lock(10000);
  if (!lock) {
    Serial.println("[tileroots] SD busy");
    return;
  }
  static const char* candidates[] = {
    "/s3-lora/tiles",
    "/tiles",
    "/map_tiles",
    "/maps",
    "/maps/tiles",
    "/s3-lora/s3-lora/tiles",
    "/sdcard/s3-lora/tiles",
    "/"
  };
  Serial.println("[tileroots] begin");
  if (!sdStorage.available) {
    Serial.printf("[tileroots] SD unavailable: %s\n", sdStorage.status);
    Serial.println("[tileroots] end");
    return;
  }
  for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
    Serial.printf("[tileroots] %s score=%u\n", candidates[i], (unsigned)scoreMapTileRoot(candidates[i]));
  }
  Serial.printf("[tileroots] selected=%s found=%s\n", mapTileRoot, mapTileRootFound ? "true" : "false");
  Serial.println("[tileroots] end");
}

static const char* pathBasename(const char* path) {
  if (!path) return "";
  const char* slash = strrchr(path, '/');
  return slash ? slash + 1 : path;
}

static long parseTileNumber(const char* text) {
  if (!text || !text[0]) return -1;
  char temp[24];
  strlcpy(temp, pathBasename(text), sizeof(temp));
  char* dot = strchr(temp, '.');
  if (dot) *dot = '\0';
  char* end = nullptr;
  long value = strtol(temp, &end, 10);
  return end == temp ? -1 : value;
}

static void printSdTileSummary() {
  SdLock lock(30000);
  if (!lock) {
    Serial.println("[tiles] SD busy");
    return;
  }
  Serial.println("[tiles] begin");
  if (!sdStorage.available) {
    Serial.printf("[tiles] SD unavailable: %s\n", sdStorage.status);
    Serial.println("[tiles] end");
    return;
  }
  detectMapTileRoot(true);
  Serial.printf("[tiles] card=%s total=%llu used=%llu root=%s found=%s\n",
                sdStorage.cardType,
                (unsigned long long)sdStorage.totalBytes,
                (unsigned long long)sdStorage.usedBytes,
                mapTileRoot,
                mapTileRootFound ? "true" : "false");
  for (int zoom = MAP_TILE_MIN_ZOOM; zoom <= MAP_TILE_MAX_ZOOM; zoom++) {
    char zoomPath[64];
    buildTileRootPath(mapTileRoot, zoom, zoomPath, sizeof(zoomPath));
    if (!sdCardFilesystem().exists(zoomPath)) {
      Serial.printf("[tiles] z%d missing\n", zoom);
      continue;
    }
    File zoomDir = sdCardFilesystem().open(zoomPath);
    if (!zoomDir || !zoomDir.isDirectory()) {
      Serial.printf("[tiles] z%d not a directory\n", zoom);
      if (zoomDir) zoomDir.close();
      continue;
    }

    uint32_t xDirs = 0;
    uint32_t tileCount = 0;
    uint64_t totalBytes = 0;
    uint32_t badSize = 0;
    long minX = LONG_MAX;
    long maxX = LONG_MIN;
    long minY = LONG_MAX;
    long maxY = LONG_MIN;

    File xDir = zoomDir.openNextFile();
    while (xDir) {
      if (xDir.isDirectory()) {
        long x = parseTileNumber(xDir.name());
        if (x >= 0) {
          xDirs++;
          if (xDirs % 25 == 0) {
            Serial.printf("[tiles] z%d scanning xdirs=%lu tiles=%lu\n",
                          zoom,
                          (unsigned long)xDirs,
                          (unsigned long)tileCount);
          }
          if (x < minX) minX = x;
          if (x > maxX) maxX = x;
        }
        File tile = xDir.openNextFile();
        while (tile) {
          if (!tile.isDirectory()) {
            const char* name = tile.name();
            size_t len = strlen(name);
            if (len >= 7 && strcmp(name + len - 7, ".rgb565") == 0) {
              long y = parseTileNumber(name);
              if (y >= 0) {
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
              }
              size_t tileSize = tile.size();
              totalBytes += tileSize;
              tileCount++;
              if (tileSize != MAP_TILE_SIZE * MAP_TILE_SIZE * 2) badSize++;
            }
          }
          tile.close();
          delay(0);
          tile = xDir.openNextFile();
        }
      }
      xDir.close();
      delay(1);
      xDir = zoomDir.openNextFile();
    }
    zoomDir.close();

    if (tileCount == 0) {
      Serial.printf("[tiles] z%d empty dirs=%lu\n", zoom, (unsigned long)xDirs);
    } else {
      Serial.printf("[tiles] z%d tiles=%lu xdirs=%lu x=%ld..%ld y=%ld..%ld bytes=%llu badSize=%lu\n",
                    zoom,
                    (unsigned long)tileCount,
                    (unsigned long)xDirs,
                    minX,
                    maxX,
                    minY,
                    maxY,
                    (unsigned long long)totalBytes,
                    (unsigned long)badSize);
    }
  }
  Serial.println("[tiles] end");
}

static void inspectTileYRange(File& xDir, uint32_t* count, long* minY, long* maxY) {
  if (count) *count = 0;
  if (minY) *minY = LONG_MAX;
  if (maxY) *maxY = LONG_MIN;
  File tile = xDir.openNextFile();
  while (tile) {
    if (!tile.isDirectory()) {
      const char* name = tile.name();
      size_t len = strlen(name);
      if (len >= 7 && strcmp(name + len - 7, ".rgb565") == 0) {
        long y = parseTileNumber(name);
        if (y >= 0) {
          if (count) (*count)++;
          if (minY && y < *minY) *minY = y;
          if (maxY && y > *maxY) *maxY = y;
        }
      }
    }
    tile.close();
    tile = xDir.openNextFile();
  }
}

static void printSdTileFastSummary() {
  SdLock lock(10000);
  if (!lock) {
    Serial.println("[tilesfast] SD busy");
    return;
  }
  Serial.println("[tilesfast] begin");
  if (!sdStorage.available) {
    Serial.printf("[tilesfast] SD unavailable: %s\n", sdStorage.status);
    Serial.println("[tilesfast] end");
    return;
  }
  detectMapTileRoot(true);
  Serial.printf("[tilesfast] card=%s total=%llu used=%llu root=%s found=%s\n",
                sdStorage.cardType,
                (unsigned long long)sdStorage.totalBytes,
                (unsigned long long)sdStorage.usedBytes,
                mapTileRoot,
                mapTileRootFound ? "true" : "false");
  for (int zoom = MAP_TILE_MIN_ZOOM; zoom <= MAP_TILE_MAX_ZOOM; zoom++) {
    char zoomPath[64];
    buildTileRootPath(mapTileRoot, zoom, zoomPath, sizeof(zoomPath));
    if (!sdCardFilesystem().exists(zoomPath)) {
      Serial.printf("[tilesfast] z%d missing\n", zoom);
      continue;
    }
    File zoomDir = sdCardFilesystem().open(zoomPath);
    if (!zoomDir || !zoomDir.isDirectory()) {
      Serial.printf("[tilesfast] z%d not a directory\n", zoom);
      if (zoomDir) zoomDir.close();
      continue;
    }

    uint32_t xDirs = 0;
    long minX = LONG_MAX;
    long maxX = LONG_MIN;
    char sampleMinXPath[48] = "";
    char sampleMaxXPath[48] = "";
    File xDir = zoomDir.openNextFile();
    while (xDir) {
      if (xDir.isDirectory()) {
        long x = parseTileNumber(xDir.name());
        if (x >= 0) {
          xDirs++;
          if (x < minX) {
            minX = x;
            strlcpy(sampleMinXPath, xDir.name(), sizeof(sampleMinXPath));
          }
          if (x > maxX) {
            maxX = x;
            strlcpy(sampleMaxXPath, xDir.name(), sizeof(sampleMaxXPath));
          }
        }
      }
      xDir.close();
      xDir = zoomDir.openNextFile();
    }
    zoomDir.close();

    uint32_t minXTileCount = 0;
    uint32_t maxXTileCount = 0;
    long minXMinY = LONG_MAX;
    long minXMaxY = LONG_MIN;
    long maxXMinY = LONG_MAX;
    long maxXMaxY = LONG_MIN;
    if (sampleMinXPath[0]) {
      File sample = sdCardFilesystem().open(sampleMinXPath);
      if (sample && sample.isDirectory()) inspectTileYRange(sample, &minXTileCount, &minXMinY, &minXMaxY);
      if (sample) sample.close();
    }
    if (sampleMaxXPath[0] && strcmp(sampleMaxXPath, sampleMinXPath) != 0) {
      File sample = sdCardFilesystem().open(sampleMaxXPath);
      if (sample && sample.isDirectory()) inspectTileYRange(sample, &maxXTileCount, &maxXMinY, &maxXMaxY);
      if (sample) sample.close();
    }

    Serial.printf("[tilesfast] z%d xdirs=%lu x=%ld..%ld sampleMinX=%lu y=%ld..%ld sampleMaxX=%lu y=%ld..%ld\n",
                  zoom,
                  (unsigned long)xDirs,
                  minX,
                  maxX,
                  (unsigned long)minXTileCount,
                  minXTileCount ? minXMinY : -1,
                  minXTileCount ? minXMaxY : -1,
                  (unsigned long)maxXTileCount,
                  maxXTileCount ? maxXMinY : -1,
                  maxXTileCount ? maxXMaxY : -1);
  }
  Serial.println("[tilesfast] end");
}

static void logPositionToSd(uint32_t from, const char* sourceKind, double lat, double lon, int32_t alt) {
  if (!sdStorage.available) return;
  char line[180];
  snprintf(line, sizeof(line), "%lu,!%08lX,%s,%s,%.6f,%.6f,%ld\n",
           (unsigned long)millis(),
           (unsigned long)from,
           nodeName(from),
           sourceKind ? sourceKind : "unknown",
           lat,
           lon,
           (long)alt);
  appendSdLine(SD_POSITIONS_PATH, line);
}

static void saveLastLocationToSd(double lat, double lon, int32_t alt) {
  if (!isfinite(lat) || !isfinite(lon) || lat < -90 || lat > 90 || lon < -180 || lon > 180) return;
  defaultMapLat = lat;
  defaultMapLon = lon;
  defaultMapAlt = alt;
  lastMapLocationValid = true;
  // GPS fixes arrive every second. Update RAM immediately; checkpoint the card
  // at most every 30 seconds to avoid continuous FAT/directory rewrites.
  static uint32_t lastSavedMs = 0;
  static bool saved = false;
  if (!sdWritesAllowed() || (saved && uint32_t(millis() - lastSavedMs) < 30000)) return;
  SdLock lock;
  if (!lock) return;
  char line[128];
  const int prefix = snprintf(line, sizeof(line), "%.7f,%.7f,%ld,%lu,", lat, lon, (long)alt, (unsigned long)millis());
  if (prefix < 0 || size_t(prefix) + 10 >= sizeof(line)) return;
  const uint32_t crc = SdGpt::crcUpdate(0xffffffffU, (const uint8_t*)line, prefix) ^ 0xffffffffU;
  snprintf(line + prefix, sizeof(line) - prefix, "%08lX\n", (unsigned long)crc);
  if (saveSdSnapshot(SD_LAST_LOCATION_PATH, (const uint8_t*)line, strlen(line))) { saved = true; lastSavedMs = millis(); }
}

static bool loadLastLocationFromSd() {
  SdLock lock;
  if (!lock) return false;
  if (!sdStorage.available) return false;
  const String base(SD_LAST_LOCATION_PATH);
  const String paths[] = {base, base + ".bak", base + ".tmp"};
  for (unsigned i = 0; i < 3; ++i) {
    File file = sdCardFilesystem().open(paths[i], FILE_READ);
    if (!file) continue;
    char line[128] = {};
    const size_t length = file.size();
    const bool complete = length > 0 && length < sizeof(line) && file.read((uint8_t*)line, length) == length;
    file.close();
    if (!complete || line[length - 1] != '\n') continue;
    double lat = 0, lon = 0; long alt = 0; unsigned long uptime = 0; int end = 0;
    if (sscanf(line, "%lf,%lf,%ld,%lu%n", &lat, &lon, &alt, &uptime, &end) != 4 ||
        !isfinite(lat) || !isfinite(lon) || lat < -90 || lat > 90 || lon < -180 || lon > 180) continue;
    if (line[end] == ',') {
      // A partial/checksum-failing new record must never be accepted as legacy.
      if (length != size_t(end) + 10) continue;
      bool hex = true;
      for (int n = 1; n <= 8; ++n) if (!isxdigit((unsigned char)line[end + n])) hex = false;
      const uint32_t crc = SdGpt::crcUpdate(0xffffffffU, (const uint8_t*)line, end + 1) ^ 0xffffffffU;
      if (!hex || strtoul(line + end + 1, nullptr, 16) != crc) continue;
    } else if (line[end] != '\n' || size_t(end) + 1 != length) continue;
    defaultMapLat = lat; defaultMapLon = lon; defaultMapAlt = alt; lastMapLocationValid = true;
    if (i) sdStorage.snapshotRecoveries++;
    return true;
  }
  return false;
}

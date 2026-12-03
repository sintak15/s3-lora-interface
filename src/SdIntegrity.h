#ifndef CYD_SD_INTEGRITY_H
#define CYD_SD_INTEGRITY_H
#include "SdGpt.h"

// No filesystem repair is attempted here. An uncertain write locks the volume
// against further writes, while reads of structurally valid sectors may continue.
namespace SdIntegrity {
constexpr size_t sectorBytes = 512;
constexpr uint32_t batchSectors = 8;
enum class Fault : uint8_t { None, Bounds, Read, Write, VerifyRead, VerifyMismatch, Metadata, Mirrors, Snapshot };
constexpr const char* faultText(Fault fault) {
  switch (fault) {
    case Fault::None: return "ok";
    case Fault::Bounds: return "sector outside volume";
    case Fault::Read: return "sector read failed";
    case Fault::Write: return "sector write failed";
    case Fault::VerifyRead: return "write verification read failed";
    case Fault::VerifyMismatch: return "write verification mismatch";
    case Fault::Metadata: return "invalid FAT32 metadata";
    case Fault::Mirrors: return "FAT copies differ";
    case Fault::Snapshot: return "file verification failed";
  }
  return "unknown storage fault";
}
struct Geometry {
  uint32_t reserved = 0, fatSectors = 0, clusters = 0;
  uint16_t fsInfo = 0, backupBoot = 0;
  uint8_t copies = 0, media = 0;
};
constexpr bool geometry(const uint8_t* boot, uint32_t length, Geometry& out) {
  // FatFs uses FAT zero and mirrors writes. Do not expose an active-FAT-only
  // volume under assumptions that could update the wrong allocation table.
  if (!SdGpt::fat32(boot, length) || boot[40] || boot[41]) return false;
  out.reserved = boot[14] | (uint32_t(boot[15]) << 8);
  out.fatSectors = SdGpt::le32(boot + 36);
  out.copies = boot[16]; out.media = boot[21];
  out.clusters = (SdGpt::le32(boot + 32) - out.reserved - out.copies * out.fatSectors) / boot[13];
  out.fsInfo = boot[48] | (uint16_t(boot[49]) << 8);
  out.backupBoot = boot[50] | (uint16_t(boot[51]) << 8);
  return true;
}
constexpr bool fatSector(const Geometry& g, uint32_t sector) {
  return sector >= g.reserved && uint64_t(sector) < uint64_t(g.reserved) + uint64_t(g.copies) * g.fatSectors;
}
constexpr bool validFat(const Geometry& g, uint32_t sector, const uint8_t* bytes) {
  if (!fatSector(g, sector)) return true;
  const uint32_t base = ((sector - g.reserved) % g.fatSectors) * 128;
  for (uint32_t i = 0; i < 128 && base + i < g.clusters + 2; ++i) {
    const uint32_t value = SdGpt::le32(bytes + i * 4) & 0x0fffffff;
    if (base + i == 0) { if (value != (0x0fffff00U | g.media)) return false; }
    else if (base + i == 1) { if ((value & 0x03ffffffU) != 0x03ffffffU) return false; }
    else if (value != 0 && !(value >= 2 && value < g.clusters + 2) && value < 0x0ffffff7U) return false;
  }
  return true;
}
constexpr bool validWrite(const Geometry& g, uint32_t sector, const uint8_t* bytes) {
  if (sector >= g.reserved) return validFat(g, sector, bytes);
  // Normal FatFs operation may update FSInfo, but never boot code, the BPB or
  // other reserved sectors. Protect both boot copies even if BPB fields overlap.
  if (sector == 0 || sector == g.backupBoot) return false;
  const bool info = g.fsInfo > 0 && g.fsInfo < g.reserved &&
                    (sector == g.fsInfo || (g.backupBoot > 0 && g.backupBoot < g.reserved && sector == uint32_t(g.backupBoot) + g.fsInfo));
  if (!info || SdGpt::le32(bytes) != 0x41615252 || SdGpt::le32(bytes + 484) != 0x61417272 || SdGpt::le32(bytes + 508) != 0xaa550000) return false;
  uint32_t free = SdGpt::le32(bytes + 488), next = SdGpt::le32(bytes + 492);
  return (free == UINT32_MAX || free <= g.clusters) && (next == UINT32_MAX || (next >= 2 && next < g.clusters + 2));
}
struct Health {
  bool writeProtected = false, fatChecked = false;
  Fault fault = Fault::None;
  uint32_t faultSector = UINT32_MAX, readRetries = 0, readErrors = 0;
  uint32_t verifiedSectors = 0, writeErrors = 0, metadataErrors = 0;
  constexpr void latch(Fault why, uint32_t sector) {
    writeProtected = true;
    if (fault == Fault::None) { fault = why; faultSector = sector; }
  }
};
struct Volume {
  Geometry layout;
  uint32_t first = 0, sectors = 0;
  Health health;
  template<class IO>
  constexpr bool checkFat(IO& io, uint8_t* work, uint8_t* verify) {
    for (uint32_t offset = 0; offset < layout.fatSectors; offset += batchSectors) {
      const uint32_t count = layout.fatSectors - offset < batchSectors ? layout.fatSectors - offset : batchSectors;
      const uint32_t sector = layout.reserved + offset;
      if (!read(io, work, sector, count, verify)) return false;
      for (uint8_t copy = 1; copy < layout.copies; ++copy) {
        if (!read(io, verify, sector + copy * layout.fatSectors, count, verify)) return false;
        bool same = true;
        for (size_t i = 0; i < count * sectorBytes; ++i) if (work[i] != verify[i]) { same = false; break; }
        if (!same) { ++health.metadataErrors; health.latch(Fault::Mirrors, sector + copy * layout.fatSectors); return false; }
      }
      if ((offset % 256) == 0) io.idle();
    }
    health.fatChecked = true;
    return true;
  }
  // IO supplies synchronous reads/writes. Work buffers are owned by the driver,
  // in internal DMA memory, and protected by the driver's transfer mutex.
  template<class IO>
  constexpr bool physicalRead(IO& io, uint8_t* bytes, uint32_t sector, uint32_t count) {
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
      if (io.read(bytes, uint64_t(first) + sector, count)) return true;
      if (attempt < 2) ++health.readRetries;
    }
    ++health.readErrors; return false;
  }
  template<class IO>
  constexpr bool read(IO& io, uint8_t* destination, uint32_t sector, uint32_t count, uint8_t* work) {
    if (!destination || !SdGpt::inside(sector, count, sectors)) { health.latch(Fault::Bounds, sector); return false; }
    while (count) {
      const uint32_t take = count < batchSectors ? count : batchSectors;
      if (!physicalRead(io, work, sector, take)) { health.latch(Fault::Read, sector); return false; }
      for (uint32_t i = 0; i < take; ++i) {
        if (!validFat(layout, sector + i, work + i * sectorBytes)) {
          ++health.metadataErrors; health.latch(Fault::Metadata, sector + i); return false;
        }
      }
      for (size_t i = 0; i < take * sectorBytes; ++i) destination[i] = work[i];
      destination += take * sectorBytes; sector += take; count -= take;
    }
    return true;
  }
  template<class IO>
  constexpr bool write(IO& io, const uint8_t* source, uint32_t sector, uint32_t count, uint8_t* work, uint8_t* verify) {
    if (health.writeProtected) return false;
    if (!source || !SdGpt::inside(sector, count, sectors)) { health.latch(Fault::Bounds, sector); return false; }
    // Validate the entire request before any sector is changed.
    for (uint32_t i = 0; i < count; ++i) {
      if (!validWrite(layout, sector + i, source + i * sectorBytes)) {
        ++health.metadataErrors; health.latch(Fault::Metadata, sector + i); return false;
      }
    }
    while (count) {
      const uint32_t take = count < batchSectors ? count : batchSectors;
      for (size_t i = 0; i < take * sectorBytes; ++i) work[i] = source[i];
      // Validate the actual DMA copy too; never pass a mutable caller buffer
      // directly to the controller or reuse it as the verification destination.
      for (uint32_t i = 0; i < take; ++i) {
        if (!validWrite(layout, sector + i, work + i * sectorBytes)) {
          ++health.metadataErrors; health.latch(Fault::Metadata, sector + i); return false;
        }
      }
      // A failed write can be partial. Do not retry or continue with more writes.
      if (!io.write(work, uint64_t(first) + sector, take)) {
        ++health.writeErrors; health.latch(Fault::Write, sector); return false;
      }
      if (!physicalRead(io, verify, sector, take)) {
        ++health.writeErrors; health.latch(Fault::VerifyRead, sector); return false;
      }
      for (size_t i = 0; i < take * sectorBytes; ++i) {
        if (work[i] != verify[i]) { ++health.writeErrors; health.latch(Fault::VerifyMismatch, sector + i / sectorBytes); return false; }
      }
      health.verifiedSectors += take;
      source += take * sectorBytes; sector += take; count -= take;
    }
    return true;
  }
};
}
#endif

#ifndef CYD_SD_INTEGRITY_TESTS_H
#define CYD_SD_INTEGRITY_TESTS_H
#include "../SdIntegrity.h"
#include "../RecoverableFile.h"
namespace SdIntegrityTests {
constexpr void put32(uint8_t* p, uint32_t value) { for (unsigned i = 0; i < 4; ++i) p[i] = value >> (8 * i); }
struct Device {
  uint8_t bytes[32 * 512] = {};
  unsigned reads = 0, writes = 0, failReads = 0, largest = 0;
  bool failWrite = false, corruptReadback = false;
  constexpr void idle() {}
  constexpr bool read(uint8_t* out, uint64_t sector, uint32_t count) {
    ++reads; if (count > largest) largest = count;
    if (failReads) { --failReads; return false; }
    if (sector + count > 32) return false;
    for (size_t i = 0; i < count * 512; ++i) out[i] = bytes[sector * 512 + i];
    if (corruptReadback && writes) out[0] ^= 1;
    return true;
  }
  constexpr bool write(const uint8_t* in, uint64_t sector, uint32_t count) {
    ++writes; if (count > largest) largest = count;
    if (sector + count > 32) return false;
    for (size_t i = 0; i < count * 512; ++i) bytes[sector * 512 + i] = in[i];
    // Simulate a card that changes storage and then reports failure.
    return !failWrite;
  }
};
constexpr SdIntegrity::Volume volume() {
  SdIntegrity::Volume v{};
  v.first = 4; v.sectors = 28;
  v.layout = {2, 1, 126, 1, 0, 2, 0xf8};
  return v;
}
constexpr bool transfer(unsigned fault) {
  Device io; auto v = volume();
  uint8_t input[512] = {}, output[512] = {}, work[4096] = {}, verify[4096] = {};
  input[0] = 42;
  if (fault == 1) io.failReads = 2;
  if (fault == 2) io.failReads = 3;
  if (fault == 3) io.failWrite = true;
  if (fault == 4) io.corruptReadback = true;
  const bool ok = v.write(io, input, 4, 1, work, verify);
  if (fault == 0 || fault == 1) {
    return ok && !v.health.writeProtected && v.health.verifiedSectors == 1 && io.writes == 1 &&
           v.health.readRetries == (fault == 1 ? 2U : 0U) && io.bytes[(v.first + 4) * 512] == 42;
  }
  const unsigned writes = io.writes;
  const auto why = fault == 2 ? SdIntegrity::Fault::VerifyRead : fault == 3 ? SdIntegrity::Fault::Write : SdIntegrity::Fault::VerifyMismatch;
  if (ok || !v.health.writeProtected || v.health.fault != why || writes != 1) return false;
  if (v.write(io, input, 5, 1, work, verify) || io.writes != writes) return false;
  // A latched write fault never prevents otherwise valid reads.
  io.corruptReadback = false;
  return v.read(io, output, 4, 1, work) && output[0] == 42;
}
constexpr bool failedRead() {
  Device io; auto v = volume(); io.failReads = 3;
  uint8_t out[512] = {}, work[4096] = {};
  if (v.read(io, out, 4, 1, work) || io.reads != 3 || v.health.readRetries != 2 || v.health.fault != SdIntegrity::Fault::Read) return false;
  return v.read(io, out, 4, 1, work) && v.health.writeProtected;
}
constexpr bool bounds(unsigned bad) {
  Device io; auto v = volume(); uint8_t input[512] = {}, work[4096] = {}, verify[4096] = {};
  uint32_t sector = bad == 0 ? v.sectors : bad == 1 ? UINT32_MAX - 1 : 4;
  uint32_t count = bad == 0 ? 1 : bad == 1 ? 4 : 0;
  return !v.write(io, input, sector, count, work, verify) && io.writes == 0 && io.reads == 0 && v.health.fault == SdIntegrity::Fault::Bounds;
}
constexpr bool metadata() {
  auto v = volume(); Device io;
  uint8_t input[1024] = {}, work[4096] = {}, verify[4096] = {};
  put32(input, 0x0ffffff8); put32(input + 4, 0x07ffffff); // dirty shutdown bit is legal
  put32(input + 8, 0xafffffff); // high nibble is reserved, low 28 bits are EOC
  if (!SdIntegrity::validFat(v.layout, 2, input)) return false;
  put32(input + 12, 0x0ffffff7); // bad-cluster marker is legal
  if (!v.write(io, input, 2, 1, work, verify)) return false;
  put32(input + 512, 0x0ffffff8); put32(input + 516, 0x0fffffff);
  put32(input + 520, 0x34322c31); // CSV bytes accidentally targeted at a FAT sector
  const unsigned writes = io.writes;
  return !v.write(io, input, 2, 2, work, verify) && io.writes == writes && v.health.fault == SdIntegrity::Fault::Metadata && v.health.faultSector == 3;
}
constexpr bool metadataRead() {
  auto v = volume(); Device io; uint8_t output[512] = {}, work[4096] = {};
  io.bytes[(v.first + 2) * 512] = '1';
  return !v.read(io, output, 2, 1, work) && io.writes == 0 && v.health.writeProtected && v.health.metadataErrors == 1;
}
constexpr bool reserved() {
  auto v = volume(); uint8_t info[512] = {};
  put32(info, 0x41615252); put32(info + 484, 0x61417272); put32(info + 508, 0xaa550000);
  put32(info + 488, UINT32_MAX); put32(info + 492, UINT32_MAX);
  if (!SdIntegrity::validWrite(v.layout, 1, info) || SdIntegrity::validWrite(v.layout, 0, info)) return false;
  put32(info + 488, v.layout.clusters + 1);
  if (SdIntegrity::validWrite(v.layout, 1, info)) return false;
  put32(info + 488, 0); put32(info + 492, 1);
  return !SdIntegrity::validWrite(v.layout, 1, info);
}
constexpr bool fatScan(unsigned fault) {
  auto v = volume(); Device io;
  uint8_t work[4096] = {}, verify[4096] = {};
  for (uint32_t sector = 2; sector <= 3; ++sector) {
    uint8_t* b = io.bytes + (v.first + sector) * 512;
    put32(b, 0x0ffffff8); put32(b + 4, 0x0fffffff); put32(b + 8, 0x0fffffff);
  }
  if (fault == 1) put32(io.bytes + (v.first + 3) * 512 + 8, 3);
  if (fault == 2) put32(io.bytes + (v.first + 3) * 512 + 8, 1);
  if (fault == 3) io.failReads = 3;
  const bool ok = v.checkFat(io, work, verify);
  if (!fault) return ok && v.health.fatChecked && !v.health.writeProtected && io.writes == 0;
  const auto why = fault == 1 ? SdIntegrity::Fault::Mirrors : fault == 2 ? SdIntegrity::Fault::Metadata : SdIntegrity::Fault::Read;
  return !ok && !v.health.fatChecked && v.health.writeProtected && v.health.fault == why && io.writes == 0;
}
constexpr bool batches() {
  auto v = volume(); Device io;
  uint8_t input[17 * 512] = {}, output[17 * 512] = {}, work[4096] = {}, verify[4096] = {};
  for (size_t i = 0; i < sizeof(input); ++i) input[i] = uint8_t(i * 7);
  if (!v.write(io, input, 4, 17, work, verify) || io.writes != 3 || io.reads != 3 || io.largest != 8 || v.health.verifiedSectors != 17) return false;
  if (!v.read(io, output, 4, 17, work)) return false;
  for (size_t i = 0; i < sizeof(input); ++i) if (input[i] != output[i]) return false;
  // Partition prefix was never touched.
  for (size_t i = 0; i < v.first * 512; ++i) if (io.bytes[i]) return false;
  return true;
}
struct Store {
  int current = 1, backup = 9, temporary = 2;
  unsigned operations = 0, cutAfter = 99;
  bool power = true, failPromote = false, failRestore = false;
  constexpr bool currentExists() const { return current != 0; }
  constexpr bool backupExists() const { return backup != 0; }
  constexpr bool temporaryExists() const { return temporary != 0; }
  constexpr bool begin() { return power; }
  constexpr void completed() { if (++operations == cutAfter) power = false; }
  constexpr bool removeBackup() { if (!begin()) return false; backup = 0; completed(); return true; }
  constexpr bool archiveCurrent() { if (!begin()) return false; backup = current; current = 0; completed(); return true; }
  constexpr bool promoteTemporary() { if (!begin() || failPromote) return false; current = temporary; temporary = 0; completed(); return true; }
  constexpr bool restoreBackup() { if (!begin() || failRestore) return false; current = backup; backup = 0; return true; }
  constexpr bool recoverTemporary() { if (!begin()) return false; current = temporary; temporary = 0; return true; }
};
constexpr bool interruptions() {
  for (unsigned cut = 1; cut <= 3; ++cut) {
    Store s; s.cutAfter = cut;
    RecoverableFile::promote(s);
    if (s.current != 1 && s.current != 2 && s.backup != 1) return false;
  }
  Store success;
  if (!RecoverableFile::promote(success) || success.current != 2 || success.backup != 1) return false;
  Store failure; failure.failPromote = true;
  if (RecoverableFile::promote(failure) || failure.current != 1 || failure.temporary != 2) return false;
  Store rollback; rollback.failPromote = rollback.failRestore = true;
  if (RecoverableFile::promote(rollback) || rollback.backup != 1 || rollback.temporary != 2) return false;
  Store onlyBackup; onlyBackup.current = 0;
  return RecoverableFile::promote(onlyBackup) && onlyBackup.backup == 9 && onlyBackup.current == 2;
}
constexpr bool prepare() {
  Store onlyTemp; onlyTemp.current = onlyTemp.backup = 0;
  if (!RecoverableFile::prepare(onlyTemp) || onlyTemp.current != 2 || onlyTemp.temporary != 0) return false;
  Store backup; backup.current = 0;
  if (!RecoverableFile::prepare(backup) || backup.current != 9 || backup.temporary != 2) return false;
  Store failed; failed.current = 0; failed.failRestore = true;
  return !RecoverableFile::prepare(failed) && failed.backup == 9 && failed.temporary == 2;
}
static_assert(transfer(0) && transfer(1), "verify writes, recover bounded transient reads");
static_assert(transfer(2) && transfer(3) && transfer(4), "latch failed writes/readbacks/mismatches; no write retries; reads remain available");
static_assert(failedRead(), "exhausted reads protect the volume until explicit remount");
static_assert(bounds(0) && bounds(1) && bounds(2), "reject outside, overflowing and empty transfers without card IO");
static_assert(metadata() && metadataRead(), "reject CSV in allocation tables before any write or use of invalid links");
static_assert(reserved(), "protect boot sectors and validate FSInfo bounds");
static_assert(fatScan(0) && fatScan(1) && fatScan(2) && fatScan(3), "check both FATs before permitting writes; never repair or pick a mismatched copy");
static_assert(batches(), "bounded DMA batches preserve all bytes and partition prefix");
static_assert(interruptions(), "retain a recoverable generation across rename failures and interrupted promotion");
static_assert(prepare(), "never truncate the only surviving temporary/backup generation on the next save");
}
#endif

# SD integrity safeguards (v0.1.120)

The [December 2 card repair](SD_CARD_RECOVERY_2026-12-02.md) found damaged FAT
links, cross-linked files and log text inside allocation-table sectors. The
underlying cause is unconfirmed. These changes detect several failure modes
and stop further writes rather than attempting an automatic filesystem repair.

## GPT FAT32 block protection

The current 128 GB card uses the bounded GPT FAT32 driver. At mount it reads
every used allocation-table entry, checks cluster-pointer ranges and compares
the mirrored FATs before opening files for writing. This can add several seconds
to startup. An invalid entry, unreadable sector or mirror disagreement makes the
volume read-only. It does not choose a FAT copy or rewrite damaged metadata.

Every filesystem transfer uses internal DMA buffers in batches of at most eight
512-byte sectors. Every successful sector write is read back into a separate
buffer and compared byte for byte before reporting success. Reads retry at most
twice after the first failure. Writes are never retried after an uncertain result.

Writes outside the partition, to boot sectors or other reserved sectors are
rejected. FSInfo updates require valid signatures and bounded free/next-cluster
values. FAT-sector reads and writes reject impossible cluster pointers, including
ordinary CSV text accidentally passed as allocation metadata. Reserved high FAT
bits, end-of-chain markers, bad clusters and dirty-shutdown flags are handled.
Active-FAT-only volumes are unsupported; the driver does not assume FAT zero
is authoritative on such a volume.

An exhausted read, failed write, failed verification or invalid metadata latches
write protection. Ordinary reads can continue where their allocation metadata
is structurally valid. The latch persists until an explicit remount or reboot;
mount checks run again before writes resume. A remount is not a card repair.

## File safeguards

These also apply when the native Arduino SD driver mounts an MBR card:

- Event, position, chat and power logs explicitly flush each append, close it,
  reopen it and verify the resulting size and CRC of all newly appended bytes.
  A failure pauses further application writes.
- Map images, saved locations, status JSON and Game Boy saves are staged in
  `.tmp`, flushed, closed and completely read back before promotion. The old
  generation remains in `.bak`. The promoted file is verified again.
- Map snapshots and saved locations carry CRC32 checksums checked during load.
  Startup tries the main file, then backup, then temporary file. Older location
  records are accepted with their existing format checks and upgraded on the
  next successful save. They have no historical checksum to validate. The
  v0.1.121 map uses a larger image and snapshot format 3; older image dimensions
  are re-rendered from tiles without discarding the saved location.
- Game Boy saves retain their raw `.sav` format. Writes receive complete CRC
  readback verification; load can fall back to a correctly sized readable backup
  or temporary save. There is no persistent checksum for existing raw saves.
- RAM location updates remain immediate. SD location checkpoints occur at most
  every 30 seconds; automatic map-image checkpoints at most every 60 seconds.
- SD access fails closed if the shared mutex could not be allocated. Downloads
  own their path strings, so snapshot replacement guards remain valid after
  the HTTP handler returns.

## Diagnostics and recovery

The touchscreen SD status and browser Health page show a read-only integrity
fault. `/status` and the diagnostic report include `sdWriteProtected`,
`sdIntegrityStatus`, `sdWriteVerification`, `sdFatChecked`, `sdReadRetries`,
`sdReadErrors`, `sdVerifiedSectors`, `sdBlockWriteErrors`, `sdMetadataErrors`,
`sdIntegrityFaultSector`, `sdSnapshotVerified` and `sdSnapshotRecoveries`.
Fault sectors are relative to the FAT volume; `4294967295` means a file-level
fault or no specific sector. Counters describe this mount and are sampled when
the SD lock is available. Snapshot counts last for the boot.

If write protection activates, preserve diagnostics, safely power down and
back up the card on a PC before repairing it. Do not repeatedly force remounts
to keep logging on a suspect card. No firmware path formats the card on failure.

## Limits and verification

FAT is not a journaled or power-loss-safe filesystem. A sudden loss of power
can still interrupt an SD controller or a multi-sector metadata update. Readback
confirms what the card returns at that moment, not indefinite physical retention.
The mount scan checks allocation entry ranges and mirror agreement; it does not
walk every directory to detect cross-links, lost chains or ownership errors.
Unchanged, correctly sized map tiles have no installed per-tile checksum, so
arbitrary historical pixel corruption cannot be reconstructed or proven absent.
MBR cards use the native driver and do not receive the custom GPT sector guard.

`src/tests/SdIntegrityTests.h` injects transient and exhausted reads, partial
failed writes, mismatched readbacks, out-of-range requests, CSV in FAT sectors,
invalid FSInfo, interrupted renames and failed rollback. These compile-time
checks are enabled by `tools/verify_firmware.ps1` along with existing regressions.
Hardware startup time and write/read performance still require device checks.

Release validation on December 2, 2026: repository checks, browser regressions,
11 Python tests, the verification firmware build and production build passed.
A read-only PC scan of the repaired card found zero invalid entries among
3,901,150 data clusters and byte-identical FAT copies. Production guard checks
also accepted captured boot/FAT sectors, including the previously differing FAT
sector. This is a compatibility check, not a hardware endurance or power-cut test.
The CYD was offline during these checks; v0.1.120 was not flashed.

OTA image: `dist/s3-lora-interface-sd-integrity-v0.1.120-20261202.bin`
(2,152,176 bytes), SHA-256:
`930cbdb7884799815c3248b754ded8fd38b69946f5cf102beffbf698e63424ad`.

References: [Espressif FatFs/VFS documentation](https://docs.espressif.com/projects/esp-idf/en/v5.5/esp32s3/api-reference/storage/fatfs.html)
and [FatFs application notes on critical sections and power failure](https://elm-chan.org/fsw/ff/doc/appnote.html).

# SD map recovery — December 2, 2026

The CYD requested zoom 14 but displayed zoom 11. Nearby zoom-12/13 files
advertised 131072 bytes but stopped reading after 32768 bytes; a zoom-14
neighbour was missing. Remounting the card did not resolve this. Direct PC
reads also failed, and Windows found invalid FAT chains, cross-links and
damaged directories. This established filesystem corruption on the card;
the cause of that corruption was not established.

Before repairs, the FAT metadata, directory clusters and all readable non-map
content were backed up under ignored `build/map-card-recovery-20261202/`.
The full 32768-byte Pokémon save was recovered. Position/event logs were
recovered from their raw extents and verified against the complete older
archive prefixes, valid UTF-8 and expected lengths.

The user approved Windows filesystem repair. The first repair pass recovered
10000 fragments but did not finish. Those fragments were copied to the PC,
hash-verified and removed from the recovery folder. A second approved elevated
pass completed, recovering 490 more fragments. Those were also archived.
The final read-only Windows scan reported no filesystem problems.

The original map-pack plan was regenerated and matched against card entries.
**2305 affected tiles** were downloaded using the existing USGS Topo pipeline,
installed and individually checked by full SHA-256 readback. Converted damaged
directory files were preserved on the PC before rebuilding their directories.
The save and complete recovered position/event logs were restored and verified.
The pre-existing damaged Pokémon ROM could not be verified in full; its
readable portions and recovered fragments remain preserved on the PC. An
original ROM copy is needed to restore that game.

## Final PC verification

| Zoom | Installed complete-size tiles |
| --- | ---: |
| 10 | 9891 |
| 11 | 37370 |
| 12 | 81124 |
| 13 | 166401 |
| 14 | 606326 |
| Total | 901112 |

The count matches the original pack apart from its eight previously documented
source-404 gaps. There were no other missing/wrong-sized planned tiles or
directory errors. All thirteen files needed for the reported local viewport
read completely at 131072 bytes, across zooms 10-14. Existing tiles outside the
repaired set were indexed by name/size; their full pixel contents were not all
rehashed. Firmware and UART assignments were unchanged during this recovery.

Raw diagnostics, repair transcripts, backups, per-file hashes and installation
manifests remain in the ignored recovery folder. Maps were supplied by
[USGS, The National Map](https://basemap.nationalmap.gov/arcgis/rest/services/USGSTopo/MapServer).

## Full card image backup (December 3, 2026)

After repair, the complete 127,865,454,592-byte physical card was imaged to
`N:\gps\cyd-sd-full-20261202.img`. The filename retains the recovery date;
the copy and verification ran on December 3. The volume was locked during
copying so Windows could not change its contents. The source was only read.

The destination image was read back in full and its SHA-256 matched the source:
`e13e52fd669be50f6ee25a947d6481def26723dbeb3f8f29ff732cb9a2a1bc8b`.
Verification completed at 10:04 AM US Central time with no reported read errors.
The adjacent `.sha256` and `.json` files record the result. This image includes
the GPT partition metadata, filesystem, files and unallocated card space.
The image and private recovery data remain outside Git.

# Device firmware check â€” November 14, 2026

An authenticated, read-only `/status` request reached the CYD on the local
network. No firmware upload or configuration change was performed.
The MAX pin mapping remains SDA GPIO16 / SCL GPIO15.

| Item | Observed value |
| --- | --- |
| Firmware | v0.1.112, matching local `constants.h` |
| Source commit | `82b80596075e7a4b32ac1c581c8d37667e131ba9` |
| Modified source at build | `sourceDirty=true` |
| Reported build | Nov 11 2026, 23:56:44 (device build clock) |
| Running partition | app0 |
| Application size | 2,065,520 bytes |
| Battery source | MAX17048 ModelGauge, present and reliable |
| Battery sample | 91.648% SOC (92% displayed) |
| Gauge read errors | 0 across 142 attempts in this snapshot |
| Charging / runtime | Unknown / unavailable |

The running version, commit, build timestamp and application size match the
saved post-MAX17048 installation report and latest local MAX17048 production
artifact size. The device is running the latest locally versioned firmware.
The documentation sync publishes the current hardware and running-device
observations. MAX17048 firmware changes remain in the local working tree;
the remote committed firmware source still describes the earlier ADS1115 build.
Both builds use v0.1.112, so use the reported gauge and build timestamp when
distinguishing them.

Because the build contains uncommitted changes and the device exposes no source
content hash, this does not prove byte-for-byte equivalence with every current
working-tree source file. A version string alone cannot establish that.

Local authenticated status snapshots remain in ignored `build/`; credentials,
full device configuration and raw status are not published. The available local
MAX17048 binary has SHA-256
`97212daef5019152e981c0057a7f7638586fffcb326ae52dc57209786ffcd53d`.
This is a local artifact hash, not a hash read back from the device.

This check establishes firmware identity and a responsive fuel gauge at the
observation time. It does not establish electrical protection, K-off backfeed
behavior, full-charge accuracy or long-duration runtime. Follow the
[battery hardware checks](BATTERY_STATS.md) before permanent assembly.

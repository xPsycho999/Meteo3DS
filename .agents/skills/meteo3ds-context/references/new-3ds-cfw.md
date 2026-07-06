---
name: new-3ds-cfw
description: User owns a CFW New 3DS XL (boot9strap + Luma3DS) used heavily for homebrew and retro gaming
metadata: 
  node_type: memory
  type: user
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

Niklas owns a **New Nintendo 3DS XL** running custom firmware: **boot9strap + Luma3DS**
(GodMode9, FBI, Universal-Updater, Checkpoint, FTPD, etc. all present on the SD). He uses it
heavily for homebrew and retro emulation, and works on 3DS projects (themes, fastfetch port,
DSFetch, a Discord client fork, and now this weather app).

**New 3DS hardware**: ARM11 runs at 804 MHz (old 3DS only 268 MHz) — relevant for anything
CPU-heavy. Has Wi-Fi (802.11 b/g, 2.4 GHz only) for network homebrew.

Crashes show the **Luma3DS exception screen** ("An exception occurred", ARM11, processor core,
fault status, register + stack dump). A "Data abort / Translation - Section / Access type: Read"
there = an invalid memory read (null/wild pointer) in the running app.

Reach the SD over [[ftp-deploy-to-3ds]]. Safety rules: [[3ds-brick-prevention-donts]].

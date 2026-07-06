---
name: 3ds-cia-build
description: How to build an installable .cia from a libctru homebrew (makerom + bannertool + RSF) — the working recipe + the 3 gotchas that caused launch crashes
metadata:
  node_type: memory
  type: project
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

How the 3ds-wetter **.cia** (installable Home-Menu title, installed via FBI) is built — CONFIRMED
working on Niklas's New 3DS XL (2026-06-20). devkitPro ships only `smdhtool`; the CIA tools were
downloaded into `H:\Projekte\3ds-wetter\tools\`:
- **makerom** 0.18.4 (3DSGuy/Project_CTR, `makerom-v0.18.4-win_x86_64.zip`) → `tools/makerom184/makerom.exe`
  (0.19.0 also works; version was NOT the problem.)
- **bannertool** 1.2.2 (Epicpkmn11/bannertool — Steveice10's repo is gone) → `tools/bannertool/windows-x86_64/bannertool.exe`

**One-command build** (after `make` produces `3ds-wetter.elf`):
`powershell -ExecutionPolicy Bypass -File H:\Projekte\3ds-wetter\build-cia.ps1`

### ⚠️ The 3 things that made it finally boot (THE key lesson)
An installed CIA kept crashing at launch with ErrDisp **"The SD card was removed"** — and the error
was IDENTICAL no matter what I changed (compression, makerom version, FileSystemAccess flags, banner,
UniqueId). That invariance was the clue: the cause was in parts I'd never varied. Diffing against a
known-working simple homebrew CIA (**aliceinpalth/3dfetch**) revealed three missing pieces — add ALL
three:
1. **`-exefslogo` on the makerom command + `Logo: Nintendo` in the RSF** (an embedded boot logo; I had none).
2. **A RomFS partition** — even a minimal one. RSF `RomFs:\n  RootPath: romfs`, with a dummy
   `romfs/placeholder.txt`, and run makerom from the project dir so RootPath resolves. (I had no romfs.)
3. **Build the icon with `bannertool makesmdh`** (`cia/icon.bin`), NOT the Makefile's `smdhtool`
   `.smdh`. The smdhtool icon worked for the .3dsx but made the installed title fail.

Things that did NOT matter: EnableCompress true/false, makerom 0.18.4 vs 0.19.0, trimming
FileSystemAccess (3dfetch itself uses `CategoryFileSystemTool` + `DirectSdmc`, so system-ish FS flags
are fine), clean reinstall. Azahar is too lax to reproduce this (a makerom-built `.cxi` booted fine in
Azahar even while the CIA failed on hardware), so debug CIA launch ON HARDWARE.

### Working files (in `cia/`)
- `build.rsf` — `Logo: Nintendo`, `RomFs RootPath: romfs`, `Category: Application`,
  `UniqueId: 0xF2C5A`, `EnableCrypt: false`, `EnableCompress: false`, FileSystemAccess
  {CategoryFileSystemTool, DirectSdmc, DirectSdmcWrite}, full SystemCallAccess + ServiceAccessControl
  (APT:U/ac:u/cfg:u/gsp/hid/http:C/ssl:C/…) + Dependency list.
- `banner.png` (256×128), `audio.wav` (16-bit PCM stereo 22050 — bannertool needs an audio track),
  generated `banner.bin`, `icon.bin`.
- makerom call: `makerom -f cia -DAPP_ENCRYPTED=false -rsf cia/build.rsf -target t -exefslogo
  -elf 3ds-wetter.elf -icon cia/icon.bin -banner cia/banner.bin -o 3ds-wetter.cia` (`-target t` =
  test-signed; FBI on Luma installs/runs it fine).

**Deploy/install:** upload to SD (no `/cias/` dir → SD root works:
`curl.exe -T 3ds-wetter.cia ftp://192.168.0.118:5000/3ds-wetter.cia`), then **FBI → SD →
3ds-wetter.cia → Install**, launch from the Home Menu. See [[ftp-deploy-to-3ds]], [[3ds-wetter-project]].

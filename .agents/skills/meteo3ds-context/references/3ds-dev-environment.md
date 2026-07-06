---
name: 3ds-dev-environment
description: "How to build and run a libctru 3DS homebrew (toolchain paths, mandatory MSYS2 bash build command, emulator)"
metadata: 
  node_type: memory
  type: project
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

3DS homebrew build flow (shared across Niklas's 3DS projects; this `3ds-wetter` project lives at
`H:\Projekte\3ds-wetter` on the always-available NAS network drive `\\NAS-Kania\home`).

**Toolchain**: devkitPro at `C:\devkitPro` (devkitARM, libctru, citro2d/citro3d) — stays on C:,
independent of project location. Add libs with `dkp-pacman -S <pkg>` (e.g. `3ds-mbedtls`,
`3ds-opusfile`). Project layout: a standard devkitPro 3DS template `Makefile` + `source/` C files.

**Build** (env vars `DEVKITPRO`/`DEVKITARM` only resolve inside devkitPro's MSYS2 login shell,
NOT in PowerShell and NOT in the Git Bash tool):
`C:\devkitPro\msys2\usr\bin\bash.exe -lc "cd /h/Projekte/3ds-wetter && make"`
Produces `<target>.3dsx` (the runnable homebrew) plus `.elf` and `.smdh`.

⚠️ The `-l` login shell starts in the MSYS2 home dir (`/home/Niklas`, NOT the project, NOT the
Bash-tool cwd), so a bare `bash -lc "make"` fails with "keine Makedatei gefunden".

⚠️⚠️ **In THIS Claude Code Bash-tool sandbox a leading `cd <dir> &&` prefix gets STRIPPED before
execution** (confirmed 2026-06-20: `bash -lc "cd /h/... && make"` ran as just `make` and failed in
`/home/Niklas`). So the documented `cd && make` from the other 3DS projects does NOT work here.
**Use `make -C` with an absolute MSYS path instead — this is the reliable build command:**
`C:\devkitPro\msys2\usr\bin\bash.exe -lc "make -C /h/Projekte/3ds-wetter 2>&1"`
make sets CURDIR to the `-C` dir, so the devkitPro template builds correctly.

**Emulator**: Azahar (maintained Citra successor; original Citra is dead) at
`C:\Users\Niklas\AppData\Local\Microsoft\WinGet\Packages\AzaharEmu.Azahar_*\...\azahar.exe`.
Run with the `.3dsx` path as the argument. Config at `%APPDATA%\Azahar\config\qt-config.ini`
(graphics_api=Vulkan for AMD, update check off). ⚠️ Network homebrew may behave differently in
the emulator vs hardware — see [[3ds-networking-http-only]]. Always verify on real hardware too.

Deploy to hardware: [[ftp-deploy-to-3ds]]. Graphics/screenshot notes: [[3ds-homebrew-graphics]].

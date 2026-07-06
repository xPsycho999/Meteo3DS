# Project Memory — 3ds-wetter

- [3ds-wetter-project](3ds-wetter-project.md) — what this project is: a from-scratch "best weather app" homebrew for the New 3DS
- [weather-app-references](weather-app-references.md) — the two existing 3DS weather apps to draw inspiration from (not copy)
- [3ds-networking-http-only](3ds-networking-http-only.md) — use a plain-HTTP API (HTTPS cert pain on 3DS); Open-Meteo is the proven, key-free choice
- [3ds-network-worker-thread](3ds-network-worker-thread.md) — never block the main thread on network I/O (freezes HOME/START); use a worker thread + cancel
- [3ds-homebrew-graphics](3ds-homebrew-graphics.md) — citro2d for a real UI vs the text-only console; console double-buffering screenshot gotcha
- [3ds-dev-environment](3ds-dev-environment.md) — devkitPro toolchain, mandatory MSYS2 bash build command, Azahar emulator
- [ftp-deploy-to-3ds](ftp-deploy-to-3ds.md) — push a .3dsx to the real 3DS via FTPD at 192.168.0.118:5000; don't assume FTPD is running
- [3ds-cia-build](3ds-cia-build.md) — build an installable .cia (run build-cia.ps1, install via FBI); WORKING recipe + the 3 gotchas (need -exefslogo+Logo, a RomFS, and a bannertool icon or it crashes with "SD card was removed")
- [published-on-github](published-on-github.md) — app renamed to **Meteo3DS** (was "3DS Weather"; collided with Luma3DSWeather's filenames), bilingual EN/DE, public at github.com/xPsycho999/Meteo3DS (GPLv3, latest v1.0.1); UniversalDB PR #561 submitted (CI green, awaiting merge); + privacy audit (Sheepit-Colab credential leak)
- [3ds-brick-prevention-donts](3ds-brick-prevention-donts.md) — stay userland; this app can't brick anything; safety net + don'ts
- [new-3ds-cfw](new-3ds-cfw.md) — Niklas's CFW New 3DS XL (boot9strap + Luma3DS) hardware/context
- [user-niklas-quentin](user-niklas-quentin.md) — who Niklas (power-user, not a dev) and Quentin (10x dev) are; how to pitch explanations

# Meteo3DS (3ds-wetter) Project Rules

## Development Environment & Windows Network Drive (H:)
* **Network Drive Pitfall**: The workspace is on a Windows network drive (`H:\Projekte\3ds-wetter` / `\\NAS-Kania\home`). 
* **Build Command**: devkitPro variables (e.g. `DEVKITPRO`, `DEVKITARM`) resolve only inside devkitPro's MSYS2 bash. Standard `cd` command prefixes can get stripped in agent sandboxes, so a bare `cd <dir> && make` fails. 
  * **Always run the build command using `make -C` with an absolute MSYS path**:
    `C:\devkitPro\msys2\usr\bin\bash.exe -lc "make -C /h/Projekte/3ds-wetter 2>&1"`
* **Safe Directory**: Git requires `safe.directory '*'` configured locally to work on the network drive `H:`.

## Build & Deployment
* **CIA Builds**: Run the PowerShell script to build the installable `.cia`:
  `powershell -ExecutionPolicy Bypass -File H:\Projekte\3ds-wetter\build-cia.ps1`
  * *Critical CIA Gotchas*: To boot on real hardware without a launch crash, the build must have:
    1. `-exefslogo` on the `makerom` command + `Logo: Nintendo` in the `build.rsf`.
    2. A valid RomFS partition (RSF `RomFs` block pointing to `romfs/` with at least a dummy file).
    3. The icon built via `bannertool makesmdh` (not the Makefile's `smdhtool`).
* **FTP Deploy**: Upload to the 3DS via `FTPD` at `192.168.0.118:5000`.
  * *Crucial Rule*: Do not assume FTPD is running. Verify connection first:
    `Test-NetConnection 192.168.0.118 -Port 5000`
    Only attempt upload when connection is active. Suggest the user start FTPD on the 3DS if not running.

## Code & Architecture Guidelines
* **Non-blocking Network Thread**: Never run blocking network requests (`httpGet` or JSON parsing) on the main ARM11 thread. This freezes the HOME and START buttons, requiring a hard console reboot. 
  * Use a separate worker thread (`threadCreate`) with cooperative cancel (`httpSetCancel(true)`).
  * The main loop must poll status and render an animated spinner to keep the system responsive.
* **HTTP-Only APIs**: Use plain HTTP (like `http://api.open-meteo.com`) where possible to bypass 3DS HTTPS/SSL certificate verification errors. For HTTPS URLs (redirects), use:
  `httpcSetSSLOpt(&ctx, SSLCOPT_DisableVerify)`
* **Userland Safety (Brick Prevention)**: Keep execution strictly in userland (ARM11). Do not attempt ARM9 access or NAND writing. Always use SD storage (`sdmc:/3ds/Meteo3DS/`) for app assets and config.

## Git Credentials & Identity
* **Local Identity**: Maintain local pseudonymous git configurations only:
  * Name: `xPsycho999`
  * Email: `47577362+xPsycho999@users.noreply.github.com`

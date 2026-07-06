---
name: ftp-deploy-to-3ds
description: How to deploy a built .3dsx to the real 3DS over FTP (FTPD homebrew) — and why not to assume FTPD is running
metadata: 
  node_type: memory
  type: project
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

Niklas's New 3DS XL (CFW) runs the **FTPD** homebrew as an FTP **server**. When open it listens on
`192.168.0.118:5000` (port 5000, FTPD's default — NOT 21; IP/port can change, confirm per session).
Anonymous login (no user/pass). FTP root maps to the **SD card root** (`sdmc:/` ⇔ `/`).

**Deploy a build from this Windows PC** (no WinSCP needed — `curl.exe` ships with Windows):
`curl.exe -T "H:\Projekte\3ds-wetter\<target>.3dsx" "ftp://192.168.0.118:5000/3ds/<target>.3dsx"`
The Homebrew Launcher lists `.3dsx` files from `/3ds/`, so that path makes the app appear
(refresh/reopen the launcher to see it). Verify by listing `/3ds/` and checking the size matches.
URL-encode paths: space→`%20`, `&`→`%26`, `[`→`%5B`, `]`→`%5D`. Back up before overwriting.

⚠️ **Do NOT assume FTPD is running.** Niklas does NOT keep it open; it's a homebrew app he must
launch on the console first (he announces "FTPD up"). Only attempt an upload when he says it's open.
Otherwise test reachability first (`Test-NetConnection 192.168.0.118 -Port 5000`) and, if it fails,
ask him to open FTPD rather than retrying blindly. Before bulk transfers, remind him to move the
3DS next to the router (~1–2 MiB/s there vs ~100–500 KiB/s in his room).

Build first to get the latest `.3dsx`: [[3ds-dev-environment]]. For fast iteration, `3dslink`
netloading builds-and-launches without writing to the SD.

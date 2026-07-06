---
name: 3ds-wetter-project
description: "What the 3ds-wetter project is — Niklas's from-scratch 'best weather app' homebrew for the New 3DS"
metadata: 
  node_type: memory
  type: project
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

`3ds-wetter` (at `H:\Projekte\3ds-wetter`) is Niklas's new project: build the **best weather
homebrew app for the Nintendo 3DS**, from scratch. Full design doc at
`H:\Projekte\3ds-wetter\PLAN.md` (architecture, modules, data model, UI layout, Open-Meteo
endpoints, M0–M7 roadmap).

**STATUS (2026-06-20): M1 done + tested on hardware.** citro2d app builds (`make -C`), deploys via
FTPD, runs on Niklas's New 3DS XL. Working: live Open-Meteo current conditions (temp, feels,
humidity, wind+dir, precip, UV, WMO→German text), day/night background, German umlauts render
fine via the system font (UTF-8 string literals), IP auto-location at startup (ip-api.com), manual
city search via swkbd + Open-Meteo geocoding (Y button), and persistence to
`sdmc:/3ds/wetter/config.json` (survives restart). Source files: `main.c`, `http.c`, `weather.c`,
`geocode.c`, `config.c`, `theme.c`, `icons.c`, `bignum.c`. IP geolocation is ISP-level approximate
(gave Hagen for a Mülheim connection) — inherent; manual override is the fix.

**M2 done:** per-condition + day/night gradient theme (`theme.c`), animated vector weather icons
drawn with citro2d primitives (`icons.c`: sun/moon/cloud/rain/snow/fog/thunder, with rotating rays,
falling drops/flakes, cloud drift), crisp seven-segment vector temperature with a degree ring
(`bignum.c`) — replaced the blurry up-scaled system font. Top-screen panel is hardware-limited to
400×240 (can't improve panel resolution).

**M2.1 done (critical fix):** weather fetch moved to a background worker thread — see
[[3ds-network-worker-thread]] — so the UI/HOME/START stay responsive while loading (previously a
slow fetch froze the console, requiring a hard reset). Added cooperative HTTP cancel for fast quit.

**M3 done:** data model is `Forecast` (current + 24 hourly + 7 daily + utc_offset, one request,
`timeformat=unixtime`). **M5 done:** air quality + pollen (second request to
`air-quality-api.open-meteo.com` in the worker; EU-AQI badge, PM2.5/PM10, grass/birch/mugwort pollen
levels). **M4 done:** multi-city — `config.json` is now `{"active":N,"cities":[{name,lat,lon}...]}`
(legacy single-city files auto-migrate on load), up to MAX_CITIES=6.

Bottom screen has **5 touch tabs** (Heute / Stündl. / 7 Tage / Luft / Städte; also L/R). Stündlich
is a temperature line graph + precip bars. Städte tab: tap a city to switch, tap the red "X" to
delete, "+ Stadt hinzufügen" to search. **D-pad ◄/► quick-switches cities**; top screen shows
"i/n". Confirmed on hardware 2026-06-20: all tabs, µg/m³ renders, START quits during load (worker
thread fix holds), multi-city add/switch/delete/persist all work.

**Installable as `.cia` (Home-Menu title) — WORKING** as of 2026-06-20 after a long debug; see
[[3ds-cia-build]] for the recipe and the 3 gotchas (needs -exefslogo+Logo, a RomFS, and a
bannertool-built icon, else ErrDisp "SD card was removed" at launch). Also ships as `.3dsx` (HBL).

**Polish round done (2026-06-20):** custom 48×48 app icon (`icon.png` in project root, auto-picked
by the Makefile → SMDH; sun+cloud on blue gradient); a **settings overlay** opened with **SELECT**
(toggle °C/°F, km/h/m/s — converted locally at draw time, no refetch; "Standort per IP hinzufügen"
via a JOB_IPADD worker job); units persisted in config.json (`unitF`,`windMs`); nicer two-tone
clouds (shaded underside + highlight) and a soft sun glow in `icons.c`. **Possible future: TTF/t3x
font or icon assets, hourly scroll, weather alerts, more pollen types.**

**Decided direction (user picked all four differentiators + citro2d + plan-first):** C +
devkitPro/libctru, **citro2d** graphical UI (weather icons, top = current conditions, bottom = touch
tabs Heute/Stündlich/7-Tage/Städte/Einstellungen). Backend **Open-Meteo over plain HTTP** (no API
key — see [[3ds-networking-http-only]]): forecast `api.open-meteo.com`, geocoding
`geocoding-api.open-meteo.com` (`language=de`), air quality `air-quality-api.open-meteo.com`. Focus
areas: polished optics + animations (theme per weather + day/night), more data (AQI + pollen),
top-tier touch UX, German-first. JSON via jsmn, config at `sdmc:/3ds/wetter/config.json` (≤20
cities). **Biggest open risk: confirm plain HTTP works on all three subdomains on real hardware
(M1).** Next step planned: M0+M1 (scaffold + one real forecast fetch shown as text).

**Build/deploy/test flow** is the same as Niklas's other 3DS homebrew: devkitPro MSYS2 bash with the
mandatory `cd` ([[3ds-dev-environment]]), Azahar emulator for quick checks, FTPD deploy to the real
New 3DS XL at 192.168.0.118:5000 ([[ftp-deploy-to-3ds]]). Entirely userland/SD work — safe, no brick
risk ([[3ds-brick-prevention-donts]]).

User & device: [[user-niklas-quentin]], [[new-3ds-cfw]]. Networking design: [[3ds-networking-http-only]].
UI options: [[3ds-homebrew-graphics]].

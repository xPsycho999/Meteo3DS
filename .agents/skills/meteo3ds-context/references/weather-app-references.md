---
name: weather-app-references
description: "The two existing 3DS weather apps to draw inspiration from (not copy), with feature notes"
metadata: 
  node_type: reference
  type: reference
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

Existing 3DS weather homebrew, given by Niklas as inspiration — **inspire, do NOT copy**
(researched 2026-06-20).

**Luma3DSWeather** — https://github.com/Dzhmelyk135/Luma3DSWeather (the modern, full-featured one):
- C + devkitPro/libctru. Backend: **Open-Meteo over HTTP, no API key** (chosen to avoid 3DS HTTPS
  cert issues — see [[3ds-networking-http-only]]).
- Features to match/beat: current conditions + hourly + 7-day forecast; temp, precipitation,
  humidity, wind, UV index, sunrise/sunset; **up to 20 saved cities** with drag-and-drop reorder;
  city search via Open-Meteo geocoding; **7 UI languages** (incl. German); a weather-symbol legend.
  Language + city list persist to the SD card.

**Forecast** — https://github.com/NatTupper/Forecast (old, 2017, last v1.0.1):
- C, builds on FBI infrastructure (credits Steveice10). Sparse README. Largely superseded; useful
  only as a historical reference.

**Where "best app" can differentiate** (ideas, not commitments): polished citro2d UI with weather
icons on both screens (see [[3ds-homebrew-graphics]]), bottom-screen touch navigation, animated/
themed backgrounds per condition, auto-refresh, a clean German-first UX, day/night theming from
sunrise/sunset, and maybe an air-quality or precipitation-radar view (Open-Meteo offers AQ data).

Project context: [[3ds-wetter-project]].

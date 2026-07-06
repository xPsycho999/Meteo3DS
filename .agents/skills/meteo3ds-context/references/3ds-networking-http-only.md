---
name: 3ds-networking-http-only
description: Why a 3DS weather app should use a plain-HTTP API (HTTPS cert pain) — Open-Meteo is the proven choice
metadata: 
  node_type: memory
  type: reference
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

Networking facts that shaped the weather-app design (researched 2026-06-20, see
[[weather-app-references]]).

✅ **CONFIRMED WORKING on Niklas's New 3DS XL (2026-06-20):** the app fetches live Open-Meteo data
over the network successfully on real hardware. Implementation that works: libctru `httpcInit(0)` +
`httpcOpenContext` with **`httpcSetSSLOpt(&ctx, SSLCOPT_DisableVerify)`** (handles any HTTP→HTTPS
redirect without the old CA store rejecting the cert), follow 3xx redirects manually via the
`Location` header, and read the body in a chunked loop while `httpcDownloadData` returns
`HTTPC_RESULTCODE_DOWNLOADPENDING`. No `socInit` needed — httpc manages its own networking. Code:
`source/http.c`. The project's biggest risk is thus resolved.

Also confirmed: **ip-api.com** (`http://ip-api.com/json/`, plain HTTP) works for approximate
**IP-based auto-location** (fields `lat`, `lon`, `city`, `status:"success"`). Used as the startup
location when no saved city exists. Geocoding for manual city search: `geocoding-api.open-meteo.com`
with `language=de` (parse first `results[]` entry's `latitude`/`longitude`/`name`).

- **HTTP is easy, HTTPS is painful on 3DS.** libctru's `httpc` service can do HTTPS but the
  3DS's built-in CA store is old/incomplete, so modern TLS endpoints often fail cert validation.
  Workarounds (bundling CAs, disabling verification via `sslcDisableVerifyOption`, or linking
  mbedtls like TriCord does) all add real complexity. For a weather app, **prefer a free API that
  serves plain HTTP** so the data path is dead simple.
- **Open-Meteo** (`api.open-meteo.com`) is the proven pick: free, **no API key**, works over HTTP,
  any coordinates worldwide, and has a free **geocoding** endpoint to turn a city name into
  lat/lon. The existing Luma3DSWeather app uses it for exactly this reason. This is the planned
  backend for our app too.
- Bring up the network with libctru `socInit` (BSD sockets via the `soc` service) before any HTTP.
  3DS Wi-Fi is 2.4 GHz only. Parse JSON with a small C JSON lib (e.g. jsmn, or cJSON/RapidJSON).
- The Azahar emulator's networking can differ from hardware — always confirm fetch works on the
  real console (see [[3ds-dev-environment]], [[ftp-deploy-to-3ds]]).

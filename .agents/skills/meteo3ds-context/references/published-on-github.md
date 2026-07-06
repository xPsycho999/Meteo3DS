---
name: published-on-github
description: "The app is named Meteo3DS, bilingual (EN/DE), public on GitHub (GPLv3, v1.0.0); repo coordinates + publish setup; UniversalDB PR still pending"
metadata: 
  node_type: memory
  type: project
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

The 3ds-wetter project was made **fully bilingual** and **published on GitHub on
2026-06-20** under the name **Meteo3DS**.

**Name = Meteo3DS** (NOT "3DS Weather"). It was briefly "3DS Weather", but renamed
because Dzhmelyk135/**Luma3DSWeather** builds/ships its release as
`3ds-weather.3dsx`/`.elf`/`.smdh` — an exact filename collision (Universal-Updater
places files by name on the SD). "Meteo" is a generic descriptive word (weather), not
a protected term, so Meteo3DS is safe. Build output is now `Meteo3DS.3dsx`/`.cia`,
distinct from Luma's.

**Bilingual (EN/DE):** central `tr(de, en)` helper in `source/i18n.c`/`.h` — every UI
string is `tr("…","…")` at the call site (no key table). `i18nInit()` auto-detects the
console language via `CFGU_GetSystemLanguage` (German→`LANG_DE`, else `LANG_EN`),
called in `main()` before the splash. A saved `"lang"` field in `config.json` overrides
it (configLoad only sets `*lang` if the key exists). Toggle live in Settings.
`wmoText`/`aqiLabel`/`pollenLevel`/`windDir` (renamed from the `*De` versions) and
`weekday()` are language-aware; geocoding uses `language=%s` (`tr("de","en")`). `g_lang`
is the global (extern in i18n.h).

**Branding/rename touch points** (all now "Meteo3DS"): `TARGET` + `APP_TITLE` in
Makefile; `makesmdh -s/-l "Meteo3DS"` + elf/cia names in `build-cia.ps1`; banner text in
`cia/make-banner.ps1` (reproducible — gotcha: parenthesize arithmetic like `($H-52)`
inside `New-Object Rectangle(...)`, comma binds tighter than `-`); RSF `Title "METEO3DS"`
+ `ProductCode "CTR-H-MTEO"` (UniqueId KEPT at `0xF2C5A` — don't change, the CIA boot was
hard-won); in-app brand string in main.c; HTTP User-Agent `"Meteo3DS/1.0"` in http.c;
config dir `sdmc:/3ds/Meteo3DS`; README title + refs.

- **Repo:** https://github.com/xPsycho999/Meteo3DS — **GPL-3.0** (LICENSE copied from
  3ds-fastfetch). README modeled on 3ds-fastfetch + DSFetch house style; credits
  Luma3DSWeather + Forecast as inspiration (user had me drop "independent C code / no code
  copied" wording). Old `…/3ds-weather` URL auto-redirects.
- **Release:** latest is **`v1.0.1`** (v1.0.0 kept as history), each with BOTH
  `Meteo3DS.3dsx` and `Meteo3DS.cia`. v1.0.1 added: top-screen **Wi-Fi signal indicator**
  (`osGetWifiStrength`, with a "No WiFi signal" hint), a **15s HTTP connect/response
  timeout** (`httpcGetResponseStatusCodeTimeout` in http.c — previously none), and an
  **About/Credits screen** in Settings (`g_creditsOpen`; author/GitHub/Open-Meteo/GPL-3.0;
  back via B or tap). In-app version string `APP_VERSION` in main.c.
- **Release-notes gotcha:** a PowerShell here-string `@'...'@` as `gh release create --notes`
  got split and gh tried to glob words as asset files ("no matches found for WiFi"). Use
  `--notes-file <path>` instead (write the notes to a temp file first).
- Git identity set **locally** (not --global): `user.name "xPsycho999"`,
  `user.email "47577362+xPsycho999@users.noreply.github.com"` — keeps GitLab "krace"
  untouched. Needed `safe.directory '*'` (H: is a network drive). `.gitignore` excludes
  build/, tools/, *.3dsx/*.cia/*.elf/*.smdh, PLAN.md, shots/.
- **`gh` CLI** is NOT on PATH; full path `C:\Program Files\GitHub CLI\gh.exe` (logged in as
  xPsycho999, keyring). PowerShell wraps native git/gh stderr as red "NativeCommandError"
  even on success — check the actual result, not the stderr noise. Also: a PowerShell
  here-string `@'...'@` as a `git -m` value broke on inner double-quotes; use multiple `-m`
  flags with no inner quotes instead.

**Privacy audit done (2026-06-20):** all public-repo commit identities are the pseudonymous
noreply only (no real name/pm.me). BUT found a real leak in the OLD public repo
**`Sheepit-Colab`**: hardcoded SheepIt credentials (`-login highway999 -password …`) in the
2020 notebook — user advised to change the SheepIt password + delete/privatize that repo
(NOT yet done as of this writing). The `Niklas@DESKTOP-93C8AUJ` hits seen during the audit
were only in local `.git/logs` of fresh clones, not on GitHub.

**UniversalDB PR SUBMITTED 2026-06-21:** PR **#561** → https://github.com/Universal-Team/db/pull/561
adds `source/apps/meteo3ds.json` (lowercase filename, tab-indented). **CI green, OPEN +
MERGEABLE**, awaiting manual merge by a Universal-Team member. Entry uses category **`app`**
(matching the existing Forecast weather app, NOT "utility") and `unique_ids: [994394]`
(= `0xF2C5A` in decimal — VERIFY hex→dec with `[Convert]::ToInt64("F2C5A",16)`; an earlier
note wrongly said 994906). No `archive` block needed: our release attaches `.cia` + `.3dsx`
directly (Forecast needed `archive` only because it zips them). `image` =
`.../main/cia/banner.png`, `icon` = `.../main/icon.png`. PR flow used: create a ref in the
fork `xPsycho999/db` pointing at the CURRENT upstream master sha (forks share objects, so no
sync needed), PUT the file via the contents API on that branch, then `gh pr create
--repo Universal-Team/db --base master --head xPsycho999:add-meteo3ds`. Used `--body-file`
(not inline `--body`) to dodge PowerShell here-string splitting. See the 3ds-fastfetch
project's `universal-db-submission` memory for the general format/rules.

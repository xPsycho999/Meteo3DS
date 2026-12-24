3DS weather app. MeteoDS is the DS port: check whether weather/geocode fixes apply there too.

- Build: `make` (devkitARM, citro2d). There are no automated tests.
- `tr()` takes German first, then English. Every UI string needs both.
- Keep API URLs on plain http://. The 3DS certificate store is outdated.
- The version number is `APP_VERSION` in `source/ui.h`.
- Read the notes in `build-cia.ps1` before changing CIA packaging; they prevent a launch crash.

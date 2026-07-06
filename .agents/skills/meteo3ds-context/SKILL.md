---
name: meteo3ds-context
description: "Instructions and developer context for building, running, and debugging Meteo3DS (3ds-wetter) homebrew app on Nintendo 3DS."
---

# Meteo3DS Context Skill

This skill provides comprehensive memory and references imported from the Claude project memories for Meteo3DS (`3ds-wetter`), a weather homebrew application for the New Nintendo 3DS.

## Imported Claude Memories
The original project memory files are available under the `references/` subdirectory:
- [MEMORY.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/MEMORY.md) — Index of all project memory files.
- [3ds-wetter-project.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-wetter-project.md) — Details on milestones, features, and the Open-Meteo integration.
- [3ds-networking-http-only.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-networking-http-only.md) — Rationale and implementation details for plain-HTTP Open-Meteo queries.
- [3ds-network-worker-thread.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-network-worker-thread.md) — Multi-threaded design to avoid freezing HOME/START buttons on network I/O.
- [3ds-cia-build.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-cia-build.md) — Successful CIA build configuration and hardware launch debug gotchas.
- [ftp-deploy-to-3ds.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/ftp-deploy-to-3ds.md) — Uploading build outputs over FTPD to the real console.
- [3ds-dev-environment.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-dev-environment.md) — Build environment, toolchain commands, and emulator paths.
- [3ds-homebrew-graphics.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-homebrew-graphics.md) — Graphic layers, citro2d, and frame double-buffering.
- [new-3ds-cfw.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/new-3ds-cfw.md) — Details on Niklas's physical New 3DS XL CFW setup.
- [published-on-github.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/published-on-github.md) — Name change, bilingual support, repository setup, and UniversalDB PR.
- [weather-app-references.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/weather-app-references.md) — Breakdown of prior 3DS weather apps (Luma3DSWeather and Forecast).
- [3ds-brick-prevention-donts.md](file:///h:/Projekte/3ds-wetter/.agents/skills/meteo3ds-context/references/3ds-brick-prevention-donts.md) — Safe userland rules.

## Build and Sandbox Reference
When performing tasks in the repository, refer to the corresponding markdown files in `references/` for detailed step-by-step instructions. Remember:
- Do not run `cd && make` due to terminal sandbox limitations.
- Always use `make -C /h/Projekte/3ds-wetter` to compile.
- Test network connectivity to the 3DS before calling FTP deploy scripts.

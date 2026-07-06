---
name: 3ds-homebrew-graphics
description: "citro2d/citro3d vs the libctru console for 3DS UI, plus the double-buffering screenshot gotcha"
metadata: 
  node_type: memory
  type: reference
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

Two ways to draw on the 3DS, relevant to choosing this weather app's UI:

- **libctru console** (`consoleInit`): plain text only, easiest. Fine for fastfetch-style info,
  too limited for a polished weather app (no icons, no layout, no colored panels).
- **citro2d / citro3d**: GPU-accelerated 2D/3D. Use citro2d for a real weather UI — sprites for
  weather icons, text via citro2d text rendering, colored backgrounds, both screens (top = current
  conditions, bottom = touch list of cities / hourly / daily). This is what a "best weather app"
  needs. Bundled with devkitPro (see [[3ds-dev-environment]]); examples under
  `C:\devkitPro\examples\3ds\graphics\gpu`.

**Console-only double-buffering screenshot gotcha** (applies only if a `consoleInit` text screen is
used): call `gfxSetDoubleBuffering(GFX_TOP, false);` right after `gfxInitDefault()` and draw ONCE,
or screens flicker on hardware and Rosalina/`/luma/screenshots/` captures come out all-black (it
grabbed the blank buffer). citro2d apps that render every frame don't have this problem.

Aside: Azahar PNG screenshots of the 3DS BGR framebuffer show a red/blue channel swap
(cyan↔yellow, red↔blue) — an emulator artifact; colors are correct on hardware.

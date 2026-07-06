---
name: 3ds-brick-prevention-donts
description: "What NOT to do to avoid bricking Niklas's New 3DS — CFW safety net and homebrew dev pitfalls"
metadata: 
  node_type: memory
  type: reference
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

Brick-prevention for [[new-3ds-cfw]] (boot9strap + Luma3DS).

Reality check: on a properly set-up boot9strap + Luma3DS console a true brick is "effectively
impossible unless you are purposely trying to brick it." Most scares are recoverable software
crashes (e.g. the Luma exception screen), NOT bricks. Real bricks come from touching NAND/FIRM,
not from normal homebrew, file transfers, or this weather app.

**Safety net (so the don't are survivable):** keep a GodMode9 NAND backup (`/gm9/out/*.bin`) AND
`essential.exefs` off-device. A NAND backup is console-specific — never restore another console's.

**DEVELOPMENT (homebrew app) — things NOT to do:**
- Stay in **userland (ARM11)**. A normal libctru app — like this weather app — cannot brick
  anything. Don't reach for ARM9/NAND access unless deliberately writing a system tool.
- Don't open NAND/CTRNAND for **writing**, and never write FIRM partitions (unrecoverable without
  a hardmod). Don't use the AM service to delete/downgrade system titles.
- App writes belong on the SD card (`sdmc:/`), e.g. `sdmc:/3ds/<app>/config.json` — always safe.

When advising Niklas: confirm safety before any NAND/FIRM-touching step (he gets anxious after a
prior scare). Building/deploying/running this weather app is entirely userland and safe.

---
name: 3ds-network-worker-thread
description: "On 3DS, blocking network calls on the main thread freeze HOME/START — run fetches on a libctru worker thread"
metadata: 
  node_type: memory
  type: feedback
  originSessionId: 1e6c26ad-32d0-408c-ba14-38b123c9d37e
---

**Never do blocking network I/O on the 3DS main thread.** In 3ds-wetter the weather fetch was a
synchronous `httpGet` in the main loop; on a slow Wi-Fi link (Niklas's room) a city switch
(Kassel→Naumburg) hung for many seconds, and during that time **neither START nor the HOME button
responded — he had to hard-reset the console.**

**Why:** HOME/sleep/quit are serviced by `aptMainLoop()` each frame. While the main thread is parked
inside a blocking `httpcDownloadData`, `aptMainLoop()` isn't called, so APT can't process the HOME
press and the app appears frozen.

**How to apply (the fix that works, in `main.c` + `http.c`):**
- Run the fetch on a **libctru worker thread** (`threadCreate`, ~32 KB stack, priority `mainPrio-1`).
  Main loop posts a job via volatile flags, polls a `resultReady` flag, and keeps rendering an
  animated spinner — so START/HOME stay live and the UI never looks frozen.
- Add a **cooperative cancel** to the download loop (`httpSetCancel(true)` checked between chunks)
  so quitting mid-fetch lets `threadJoin` return quickly instead of waiting for the transfer.
- Communicate main↔worker with simple `volatile` flags + a copied request/result struct; do file
  I/O (config save) on the main thread, not the worker, to avoid races.

Same pattern will be needed for any networked 3DS homebrew (e.g. [[3ds-wetter-project]] and the
TriCord-vc Discord client). Networking design: [[3ds-networking-http-only]].

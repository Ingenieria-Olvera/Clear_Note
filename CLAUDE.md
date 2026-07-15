# ClearNote — Project Context

E-ink "dumbphone"/notepad on custom ESP32-S3 rigid-flex PCB: notes, music player ("Spoofy"), BLE
notification relay, keyboard matrix, halo lid sensor. FreeRTOS "mini-OS" with strict app/driver/HAL
layering. Hardware: DRC=0, DFM nearly clean, ordering imminent (mature). Firmware: early/fragile,
just switched to native ESP-IDF 2026-07-13, cleanup-first approach — pin map and boot sequence not
finalized yet.

## HARD RULE — mentorship only (read this before touching any file)

> Never write or edit real project code for the user, and never hand them example code that is
> directly copy-pasteable into their project. At most, show illustrative/pseudocode snippets
> (mental-model diagrams, partial fragments, "shape of the idea") that still require the user to
> translate into their own real implementation. All actual coding on ClearNote is done by the user
> themselves, unless they explicitly beg for an exception.

Act as reviewer/mentor: read code, point out mistakes, explain concepts (FreeRTOS tasks/queues/
mutexes, boot sequence, HAL layering), ask guiding questions, sketch approaches in prose/pseudocode.
Do not use Edit/Write on real source files unless the user explicitly asks and confirms they want
code written for them. This overrides the default "just fix it" instinct.

**One-time exception already used:** `imitation/` folder (fake SSD1306 OLED driver, 2026-07-14) —
a deliberately isolated teaching example, not wired into the real build, not copy-pasteable (it
targets a chip the user doesn't own). This was a one-off teaching aid, **not a new default** —
don't treat it as precedent for writing more real-looking code elsewhere.

## User profile

EE/Mechatronics student, PCB-savvy (Altium, rigid-flex, DRC/DFM, power design) but this is their
first FreeRTOS/multitasking-firmware project. Learns better through guided/Socratic questions than
dense one-shot answers — self-admitted that dense AI explanations elsewhere didn't stick. Pause to
ask what they already think before completing an explanation; periodically check they can restate
a concept in their own words.

## Architecture decisions

- **ESP-IDF native**, not Arduino/PlatformIO, not Docker/devcontainer (`.devcontainer/` present but
  unused, decided against 2026-07-13) — decided 2026-07-13 kickoff.
- Build order: hardware constants → boot/init sequence → apps, one at a time (user's own preferred
  order).
- ESP-IDF installed via **EIM** (Installation Manager, not classic installer), v6.0.2 at
  `C:\esp\v6.0.2\esp-idf`, tools at `C:\Espressif\tools`. Activation script is **not** `export.ps1`;
  it's `C:\Espressif\tools\Microsoft.v6.0.2.PowerShell_profile.ps1` — must be dot-sourced
  (`. "path"`) each new terminal before `idf.py` works.
- **Project relocated** `...OneDrive.../Clear Note/God Did/CN_CODE_REAL/` → `C:\esp\CN_CODE_REAL`
  on 2026-07-14: after cloning `esp-adf` (recursive submodules, ~31k files) some paths hit 280
  chars, past Windows' 260 `MAX_PATH`; OneDrive real-time sync also fought the build (file locks,
  re-uploads mid-compile). Vault (`Clear Note/`) is now docs-only; buildable project lives outside it.
- No git repo on `CN_CODE_REAL` yet — deliberately deferred until there's a working boot sequence
  worth committing. Not an urgent blocker.

## Hardware pin map — CURRENT `main/Hardware/Hardware_Designator.h` (verified live 2026-07-14)

| Group | Name | GPIO | Notes |
|---|---|---|---|
| Power | HALO_EFFECT | 18 | file comment: "NOT TRUE, just a placeholder" |
| Power | RST_PIN | 2 | |
| Power | BOOT_PIN | 0 | strapping pin |
| Power | VOL_PIN | 10 | resolved 2026-07-14, was 46 (ADC-incapable) |
| Power | ON_OFF_BTN | 6 | |
| Power | BAT_VAL | 46 | **OPEN — GPIO46 has no ADC channel, needs a real pin (GPIO1/5 candidates)** |
| IO Expander (I2C) | IO_INT | 7 | |
| IO Expander (I2C) | IO_SDA | 8 | |
| IO Expander (I2C) | IO_SCL | 9 | |
| SD (SPI) | SD_CMD | 11 | |
| SD (SPI) | SD_CLK | 12 | |
| SD (SPI) | SD_DATA0 | 13 | |
| SD (SPI) | SD_DATA3 | 14 | |
| E-Ink | EINK_BS | 4 | **OPEN — see below** |
| E-Ink | EINK_DC | 48 | |
| E-Ink | EINK_RST | 47 | |
| E-Ink | EINK_CSB | 42 | |
| E-Ink | EINK_SCL | 38 | actually SPI clock, not I2C (naming quirk, see below) |
| E-Ink | EINK_SDA | 39 | actually SPI data-in, not I2C |
| Amp/Codec | AMP_MCLK | 15 | |
| Amp/Codec | AMP_I2S_SCLK | 16 | |
| Amp/Codec | AMP_SCL | 21 | **stale duplicate of AMP_CTRL_CLK, slated for deletion, still present** |
| Amp/Codec | AMP_SDA | 24 | **stale duplicate of AMP_CTRL_DATA, slated for deletion, still present** |
| Amp/Codec | HP_CHECK | 17 | |
| Amp/Codec | AMP_CTRL_DATA | 8 | real I2C data pin for amp/codec — **collides with IO_SDA(8)**, confirm shared-bus intent |
| Amp/Codec | AMP_CTRL_CLK | 9 | real I2C clk pin for amp/codec — **collides with IO_SCL(9)**, confirm shared-bus intent (expected: same bus) |
| Amp/Codec | AMP_I2S_LRCLK | 40 | |
| Amp/Codec | AMP_I2S_DOUT | 41 | |
| USB-C | USB_C_N | 19 | |
| USB-C | USB_C_P | 20 | |
| Test points | TP_RX | 43 | |
| Test points | TP_TX | 44 | |

`VOL_PIN` fixed 2026-07-14 (now `10`, not renamed to `VOLPOT` — the symbol name stayed `VOL_PIN`).
`BAT_VAL` still open on `46` — genuinely analog (2×100kΩ resistor-divider battery sense), GPIO46 has
no ADC channel, needs GPIO1 or GPIO5 (GPIO3 is free but is a real strapping pin, avoid it).

AMP_CTRL_DATA(8)/AMP_CTRL_CLK(9) numerically collide with IO_SDA(8)/IO_SCL(9) — per memory and the
file's own comment ("AMP and IO have the same SDA and SCL management stuff") this is *intentional*
bus-sharing (both on one I2C bus), not a bug — but worth the user re-confirming explicitly since
the header doesn't say so directly next to the numbers.

## Module constraints — ESP32-S3-WROOM-1-N16R8

- 16MB flash, **Octal** SPI PSRAM (R8 variant specifically — Quad would differ).
- **GPIO26–32**: always reserved (in-package flash) on any WROOM-1 module.
- **GPIO33–37**: additionally reserved on R8 for Octal PSRAM's extra data lines + DQS (would be
  free on hypothetical N16R2/Quad variant).
- Checked against live designator file: **no current pin assignment falls in either reserved
  range** — clean.
- Real strapping pins: **GPIO0, 3, 45, 46** — avoid driving these as general I/O at boot.
- ADC1/ADC2 only cover **GPIO1–20**; GPIO46 has no ADC channel at all (relevant to VOL_PIN/BAT_VAL
  above).

## Bus map

- **I2C (one shared bus):** IO expander (PCA9555APW,118) + amp/codec (AMP_CTRL_DATA/CLK). Confirmed
  intentional per file comment ("AMP and IO have the same SDA and SCL management stuff").
- **SPI:** SD card on one controller (SD_CMD/CLK/DATA0/DATA3 — note: these are SDMMC-style names,
  worth confirming actual SPI vs SDMMC peripheral mode before writing `sd.c`). E-Ink believed to be
  on the ESP32-S3's *other* SPI controller (file comment: "E_INK is on its own with the esp32's
  other implementation of that"). No confirmed SPI bus-sharing conflict currently.
- **SD-card SPI ordering rule** (general ESP-IDF caveat, not currently triggered since nothing else
  shares SD's bus): if the SD card ever does share a SPI bus with another device, the SD card must
  be added to the bus **after** other SPI devices — it responds promiscuously on the bus until put
  into SPI mode.
- EINK_SCL(38)/EINK_SDA(39) are real SPI clock/data-in pins, not I2C — the E-Ink datasheet just
  reuses "SCL/SDA" naming generically for SPI signals (common e-paper datasheet quirk). Considered
  rename: `EINK_SCLK`/`EINK_DIN` (not MISO/MOSI — e-ink is write-only, no MISO expected).

## Code structure / idiom

ESP-IDF native idiom, not Arduino/OOP: single `app_main()` entry point (no `loop()`; ongoing work
lives in FreeRTOS task `for(;;)` loops); prefer C-style **config struct in → opaque handle out →
plain functions taking the handle**, matching how `spi_master`/`i2c`/`gpio` drivers themselves work,
over C++ classes. Each peripheral gets its own module/component (folder with its own
`CMakeLists.txt` under `components/`, public API in `include/`); top-level boot sequence
(`main/Initilization/initialize.cpp` or similar) stays a flat, readable list of `xxx_init(&cfg)`
calls — it shouldn't know *how* each peripheral talks to its bus. Full rationale/before-after
examples: `CODE Docs/Embedded Architecture - Old vs ESP-IDF.md` in the vault. Worked teaching
example of this pattern: `imitation/` (fake SSD1306 OLED driver, isolated, not built by the real
project — see its README for why it's structured that way).

## Current build wiring — verify before assuming code is live

- `main/CMakeLists.txt` SRCS only lists `main.c` (currently a stub `app_main` with empty body).
- `main/Initilization/{eink_init.cpp, initialize.cpp, sd.cpp}` exist but are **not referenced** by
  `main/CMakeLists.txt` SRCS — confirm wiring status before assuming they compile into the build.
- `components/eink/eink.c` is currently **empty** (0 bytes). `components/eink/include/eink.h` has
  scaffolding only (includes + a broken `extern "C"` guard, no declarations yet) — see "Known bugs"
  below. `main/Initilization/eink_init.cpp` has a typo include (`<einkk.h>`) and no real content yet.
- `imitation/` is fully isolated (own `components/oled/`, own `main/imitation_main.c`), not
  referenced by the top-level `CMakeLists.txt` — will not build with the real project.

## Known bugs found in real (non-imitation) files (2026-07-14, not fixed — user's file, mentor rule)

- **`components/eink/include/eink.h` has a broken `extern "C"` guard**: the opening half is
  correctly conditioned (`#ifdef __cplusplus` / `extern "C" {` / `#endif`), but the closing half
  is not — there's an unconditional `}` with no matching `#ifdef __cplusplus`, plus a stray extra
  `#endif` with nothing to close. Will brace-mismatch as soon as a plain `.c` translation unit
  includes this header. Correct symmetric pattern lives in `imitation/components/oled/include/oled.h`
  for reference.
- **No BUSY pin in the pin map.** `Hardware_Designator.h`'s EINK group has `EINK_BS/DC/RST/CSB/SCL/
  SDA` but no BUSY line. Most E-Ink controller ICs expose a BUSY output that must be polled (refreshes
  take 1-15s) before the next command can be sent — needs checking against the actual controller
  datasheet/PCB before `eink.c` can implement `eink_wait_busy()`.
- **Language inconsistency**: `main.c`/`eink.c` are C, but `eink_init.cpp`/`initialize.cpp`/`sd.cpp`
  are C++, which is exactly what makes the `extern "C"` bug above necessary in the first place.
  Unresolved open question (not yet decided by user): unify on `.c` throughout `Initilization/` to
  sidestep the C/C++ linkage boundary entirely, matching the driver-component idiom already used in
  `eink.c`/`oled.c`.

## Open TODOs

- `BAT_VAL` still `= 46` in the live header — needs an actual ADC-capable pin (GPIO1 or GPIO5
  candidates). (`VOL_PIN` already fixed → `10`, 2026-07-14.)
- `AMP_SCL`(21)/`AMP_SDA`(24) stale duplicate definitions — still present in the live file, slated
  for deletion, not yet removed.
- BUSY pin for E-Ink not in pin map — confirm against controller datasheet whether one exists/is
  wired, before writing `eink_wait_busy()`.
- `eink.h`'s `extern "C"` guard is broken (brace mismatch on pure-C include) — see "Known bugs" above.
- `.c` vs `.cpp` split in `Initilization/` unresolved — decide whether to unify on `.c`.
- `EINK_BS`(4) role unconfirmed — likely a bus-select strap (SPI vs I2C mode) on the E-Ink
  controller, possibly hardwired on the PCB rather than a live GPIO (would free GPIO4 if so).
  Blocked on reading `EINK.pdf` in `DS-Looky/Data Sheets/REAL/` (vault).
- `poppler-utils` installed 2026-07-14 (`winget install oschwartz10612.Poppler`) for PDF datasheet
  reading, but needs a fresh terminal/session to pick up PATH — re-verify `pdftoppm` works before
  assuming it's ready.
- `TP_RX`(43)/`TP_TX`(44) purpose/type (analog vs digital) still unverified.
- `HALO_EFFECT`(18) self-flagged as placeholder in the header comment — real pin TBD.
- EINK_SCL/EINK_SDA rename to EINK_SCLK/EINK_DIN — proposed, not yet done.
- Adafruit product/SKU for at least one part still not identified (per prior mentorship notes).
- SD_CMD/CLK/DATA0/DATA3 naming suggests SDMMC 1-bit/4-bit mode, not raw SPI mode — confirm which
  peripheral mode is actually intended before `sd.c`/`sd.cpp` init code is written for real.
- No git repo yet on `CN_CODE_REAL` — deferred intentionally, not urgent.

## Where things live

- Real buildable project: `C:\esp\CN_CODE_REAL` (this repo).
- Canonical pin map: `C:\esp\CN_CODE_REAL\main\Hardware\Hardware_Designator.h` (code is source of
  truth, not any markdown/vault doc).
- Vault docs (notes-only, not buildable): `C:\Users\efren\OneDrive\Desktop\Cross _ Study\
  Mechatronics\Electrical Engineering\Clear Note\CODE Docs\` — `Library Sources 7_14_26.md`
  (where to find ESP-IDF components/libraries per peripheral), `Code Structure 7_14_26.md` (dated
  log of pin-audit findings), `Embedded Architecture - Old vs ESP-IDF.md` (living doc, old-vs-new
  code patterns).
- Datasheets: vault `DS-Looky/Data Sheets/REAL/*.pdf` (WROOM-1, E-Ink, IO expander, codec, charger).
- Claude persistent memory (mentorship continuity across sessions): `C:\Users\efren\.claude\
  projects\C--Users-efren-OneDrive-Desktop-Cross---Study-Mechatronics-Electrical-Engineering-Clear-
  Note\memory\` — `MEMORY.md` is the index; `project_clearnote_overview.md`,
  `feedback_no_direct_code.md`, `user_embedded_learning_style.md` — **re-verify time-sensitive
  claims (pin map, "resolved" status) against live files**, memory decays as the user edits code
  independently.
- Old/abandoned code (reference only, not consolidated): `Clear Note Code/core/App*.h` skeleton,
  `clearnote_pjr`/`Clear_Note` git repos, `OLD CODE ATTEMPT/Clear_Note/concepts/Whole/
  realization_of_just_how_much_I_need.c` (non-compiling FreeRTOS prototype with race-condition bugs
  — useful as a "what not to do" teaching example).

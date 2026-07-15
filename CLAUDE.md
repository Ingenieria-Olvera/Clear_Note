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

**Sanctioned annotation mode (2026-07-14 evening, user-invited):** user explicitly asked for
`// MENTOR NOTE [M#]` comments added directly into real files, cross-referenced from vault doc
`Mentor Review 7_14_26.md`. Comments only, zero functional code — this remains the ceiling.
M1–M13 placed across eink.h, IO_Expander.h, codac.h, sd_card.h, initialize.cpp,
Hardware_Designator.h. User may delete them as they fix things; don't re-add stale ones.
Note: user planted a deliberate trap (designator include in IO_Expander.h, "ADDING THIS HERE TO
SEE IF YOU FLAG IT") — they test the mentor; stay sharp.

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
- **Git repo now EXISTS on `CN_CODE_REAL`** (2026-07-14 evening, user-initiated): branch
  `firmware`, one commit, 37 files tracked, `esp-adf/` + `build/` correctly gitignored. Push to
  GitHub failed only because remote URL has a typo — `Ingeneria-Olvera` should be
  `Ingenieria-Olvera` (repo: https://github.com/Ingenieria-Olvera/Clear_Note, old schematics/code
  live on its `main`; new work pushes to `firmware` branch so histories never collide). Fix is
  `git remote set-url` — commands in vault `Mentor Review 7_14_26.md` §6. Note `.gitignore` also
  ignores `sdkconfig` (decide later whether to commit it or a `sdkconfig.defaults`).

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
| Amp/Codec | AMP_SCL | 21 | ~~stale duplicate~~ — commented out by user 2026-07-14, resolved |
| Amp/Codec | AMP_SDA | 24 | ~~stale duplicate~~ — commented out by user 2026-07-14, resolved |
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

## Current build wiring — verify before assuming code is live (updated 2026-07-14 evening)

- **User restructured components 2026-07-14 evening**: now `components/{Codac, EInk, IO_Expander,
  SD-Card, USB_C}`, each with `include/*.h` + `*.c` + `CMakeLists.txt`. Old `components/eink` is
  gone (now `EInk`). Headers have real scaffolding (config structs, some declarations); all five
  `.c` files are 0 bytes except eink.c (includes + TAG only).
- **All five component `CMakeLists.txt` are 0 bytes** — nothing registers, so NOTHING the user
  wrote is in the build yet. `main/CMakeLists.txt` SRCS still only `main.c` (empty `app_main`
  stub). This is also why VS Code shows red everywhere (IntelliSense has no compile map). First
  milestone agreed: fill EInk's CMakeLists (reference: `imitation/components/oled/CMakeLists.txt`),
  fix syntax blockers, get `idf.py build` green.
- `main/Initilization/{eink_init.cpp, initialize.cpp, sd.cpp}` still not referenced by SRCS.
- `imitation/` still fully isolated, not built. `components/EInk/EINKREFERENCE.md` = pasted
  Adafruit_EPD.cpp (Arduino C++) — agreed use: behavior reference (init sequences, busy-wait),
  NOT structure reference.

## Known bugs in real files (updated 2026-07-14 evening; user fixes them, mentor rule — inline
`// MENTOR NOTE [M#]` comments mark each one in-file; full index in vault `Mentor Review 7_14_26.md`)

- ~~broken `extern "C"` guard in eink.h~~ — **FIXED BY USER 2026-07-14**, both halves correct.
  But guard is **missing entirely** in codac.h / IO_Expander.h / sd_card.h [M8].
- **Comma-in-signature** (won't compile): `amp_init(const amp_config_t, *config)` [M10] and
  `IO_Expander_init(const IO_Expander_t, *config)` [M7]. eink_init's is correct — user knows the
  right form.
- **Driver headers include `main/Hardware/Hardware_Designator.h`**: eink.h [M1] (sincere) and
  IO_Expander.h [M5] (deliberate trap, flagged). Path can't resolve from components anyway.
- **`initialize.cpp` does `#include "E_INK/eink.c"`** [M12] — .c include, multiple-definition
  landmine; also path is stale (components/EInk now).
- **Fake/garbled types**: `i2c_host_device I2C_CON` in codac.h [M9]; `i2s_comm_mode_t
  int_fast32_t;` (two types, no field name) in IO_Expander.h [M6]; `spi_bus_config_t spi_host`
  in sd_card.h; half-finished `#include "driver/"` in sd_card.h [M11].
- **Dimension contradiction**: eink.h says 416×240, initialize.cpp says 240×416 [M2];
  `EINK_FRAMEBUFFER_SIZE` referenced but undefined.
- `eink_init.cpp` still has `<einkk.h>` typo (double-k, and angle brackets should be quotes).
- **No BUSY pin in the pin map** — though user added `pin_busy` to `eink_config_t` unprompted
  (good sign); hardware-side question still open against EINK.pdf.
- Language inconsistency (.c drivers vs .cpp Initilization) still unresolved.
- "Codac" naming: chip is a "codec" — rename suggested [M10] before it spreads.

## Open TODOs

- `BAT_VAL` still `= 46` in the live header — needs an actual ADC-capable pin (GPIO1 or GPIO5
  candidates). (`VOL_PIN` already fixed → `10`, 2026-07-14.)
- ~~`AMP_SCL`(21)/`AMP_SDA`(24) stale duplicates~~ — commented out by user 2026-07-14, done.
- BUSY pin for E-Ink not in pin map — confirm against controller datasheet whether one exists/is
  wired, before writing `eink_wait_busy()`.
- ~~`eink.h`'s `extern "C"` guard broken~~ — fixed by user 2026-07-14; guards still MISSING in
  codac.h / IO_Expander.h / sd_card.h.
- `.c` vs `.cpp` split in `Initilization/` unresolved — decide whether to unify on `.c`.
- `EINK_BS`(4) role unconfirmed — likely a bus-select strap (SPI vs I2C mode) on the E-Ink
  controller, possibly hardwired on the PCB rather than a live GPIO (would free GPIO4 if so).
  Blocked on reading `EINK.pdf` in `DS-Looky/Data Sheets/REAL/` (vault).
- `poppler-utils` installed 2026-07-14 (`winget install oschwartz10612.Poppler`) for PDF datasheet
  reading, but needs a fresh terminal/session to pick up PATH — re-verify `pdftoppm` works before
  assuming it's ready.
- ~~`TP_RX`(43)/`TP_TX`(44) analog vs digital~~ — answered [M13]: GPIO43/44 are default UART0
  TX/RX; test points are a digital serial-console tap.
- `HALO_EFFECT`(18) self-flagged as placeholder in the header comment — real pin TBD.
- EINK_SCL/EINK_SDA rename to EINK_SCLK/EINK_DIN — proposed, not yet done.
- Adafruit product/SKU for at least one part still not identified (per prior mentorship notes).
- SD_CMD/CLK/DATA0/DATA3 naming suggests SDMMC 1-bit/4-bit mode, not raw SPI mode — confirm which
  peripheral mode is actually intended before `sd.c`/`sd.cpp` init code is written for real.
- Git: fix remote URL typo (`Ingeneria` → `Ingenieria`), commit today's work, first push to
  `firmware` branch — commands in `Mentor Review 7_14_26.md` §6.
- Fill component CMakeLists (EInk first) → `idf.py build` green is the agreed next milestone.
- Decide I2C bus ownership (boot sequence makes the bus once, drivers get handle + address?) —
  shapes both codec and IO-expander configs [M6]/[M9]. Also SDMMC vs SPI mode decision for SD [M11].
- Open user questions answered in `Mentor Review 7_14_26.md` §5: power/button/halo component
  grouping (one `power` component = subsystem, not per-pin; halo starts inside it), when to use
  esp-adf (three tiers: IDF drivers always / middleware like esp_vfs_fat usually / ADF only for
  Spoofy later), USB_C needs no driver for flash+console (native USB-Serial-JTAG on 19/20).

## Where things live

- Real buildable project: `C:\esp\CN_CODE_REAL` (this repo).
- Canonical pin map: `C:\esp\CN_CODE_REAL\main\Hardware\Hardware_Designator.h` (code is source of
  truth, not any markdown/vault doc).
- Vault docs (notes-only, not buildable): `C:\Users\efren\OneDrive\Desktop\Cross _ Study\
  Mechatronics\Electrical Engineering\Clear Note\CODE Docs\` — `Library Sources 7_14_26.md`
  (where to find ESP-IDF components/libraries per peripheral), `Code Structure 7_14_26.md` (dated
  log of pin-audit findings), `Embedded Architecture - Old vs ESP-IDF.md` (living doc, old-vs-new
  code patterns), `C Syntax Decoder 7_14_26.md` (plain-language C syntax reference keyed to the
  imitation OLED — user's go-to when syntax won't stick; includes anti-copy-spiral exercise
  ladder, rung 4 = user writes eink.h cold for review), `Mentor Review 7_14_26.md` (2026-07-14
  end-of-day structural review; M1–M13 note index, CMake explanation, power/esp-adf/SD answers,
  git fix).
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

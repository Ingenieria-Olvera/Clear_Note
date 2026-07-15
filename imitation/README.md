# `imitation/` — a fake OLED driver, built to teach the pattern

**This is not real ClearNote code.** You don't own an OLED. Nothing here is wired to your board,
nothing here gets built by the real project (it's not referenced by the top-level `CMakeLists.txt`),
and nothing here should be copy-pasted into your real e-ink driver. What you SHOULD do is read it,
understand *why* each piece exists, and then go write your own e-ink version from scratch using
the same shape — typing it out yourself is what makes it stick.

The target chip is a **SSD1306** — a real, extremely well-documented 128x64 monochrome OLED
controller, talked to over 4-wire SPI. I picked it on purpose because electrically it's almost
exactly your e-ink situation:

| | SSD1306 OLED (this imitation) | Your real E-Ink panel |
|---|---|---|
| Bus | SPI, write-only (no MISO) | SPI, write-only (no MISO) |
| Command/data select | a `DC` (data/command) GPIO | you already have `EINK_DC` |
| Chip select | `CS` GPIO | you already have `EINK_CSB` |
| Reset | `RST` GPIO | you already have `EINK_RST` |
| Startup | send a fixed sequence of "command" bytes before anything will display | your panel needs the same — LUTs, timing, waveform setup |
| Framebuffer | a RAM array you draw into, then push to the chip in one shot | e-ink is the same idea, just with partial/full-refresh timing rules on top |

So every design decision below is one you'll make again, nearly unchanged, for `eink.c`.

## Folder layout — and *why* it's laid out this way

```
imitation/
├── components/
│   └── oled/
│       ├── CMakeLists.txt        <- tells ESP-IDF "this folder is a component"
│       ├── oled.c                <- the actual driver logic (private)
│       └── include/
│           └── oled.h            <- the public interface (what other code is allowed to call)
└── main/
    ├── oled_designator.h         <- fake pin numbers, mirrors your real Hardware_Designator.h
    └── imitation_main.c          <- a fake app_main() showing how it all gets *used*
```

**Why `components/oled/` instead of just dropping `oled.c` in `main/`?** ESP-IDF treats every
folder under `components/` (or listed as an extra component dir) as an independently reusable
library — it gets its own `CMakeLists.txt`, its own public/private split. Your `main/` folder is
supposed to be the *thin* layer that wires components together and calls their `_init()`
functions in the right order — not where the actual driver logic for every peripheral lives.
Right now your real project's `components/` folder is empty; as `eink.c`, `sd.c`, `io_expander.c`
etc. mature past "a few lines calling raw ESP-IDF functions," each is a good candidate to graduate
into its own `components/<name>/` folder just like this one.

**Why split `oled.h` (in `include/`) from `oled.c`?** This is the C equivalent of "public API"
vs. "private implementation." Anything in `oled.h` is the *contract* — what `main.c` (or any other
file) is allowed to call and depend on. Anything that's only in `oled.c` and not declared in the
header is invisible outside that file — the exact command byte values, the exact LUT array, the
exact order of GPIO toggles during reset. Callers shouldn't need to know or care about any of
that; they should only need to know "call `oled_init()`, then call `oled_write_buffer()`." This is
what makes it possible to completely rewrite the *inside* of `oled.c` later (say, switch to DMA
transfers) without touching a single line of code that calls it.

## How to actually read this

Start with `oled.h` — it's short and it's the "menu" of what this driver can do. Then read
`imitation_main.c` — it shows the driver being *used*, which will make more sense of *why* `oled.h`
looks the way it does. Then go read `oled.c` — that's where the real teaching is, in the comments
above each function explaining the reasoning, not just what the code does.

## Build-it-yourself checklist (apply this to `eink.c` when you're ready)

1. **List the physical signals.** Pull them straight from your `Hardware_Designator.h` and the
   panel's datasheet: which pins are CS/DC/RST/CLK/DIN, which are BUSY (if any), which SPI host
   (SPI2 vs SPI3) they're wired to.
2. **Write the config struct first**, before any function bodies. It's the single source of truth
   for "what does this driver need to know to start" — designing it forces you to enumerate every
   dependency up front instead of discovering them mid-implementation.
3. **Write `_init()`**: configure the non-SPI GPIOs (DC, RST — anything not part of the SPI bus
   itself) → `spi_bus_initialize()` (only once per physical bus, shared across every device on it)
   → `spi_bus_add_device()` (once per chip on that bus) → toggle RST per the datasheet's power-on
   sequence → send the chip's required init command sequence.
4. **Write the two primitives everything else is built from**: a "send one command byte" function
   and a "send N bytes of pixel/framebuffer data" function. On a DC-pin panel these are nearly
   identical, differing only in what level DC is held at.
5. **Only after 1–4 work, write the convenience layer on top** (`draw_bitmap`, `clear`, etc.) — 
   resist writing these first; they're worthless until the primitives underneath are solid.
6. **Decide your error-handling policy per call** — which failures are "abort the boot, something
   is fundamentally wrong" (`ESP_ERROR_CHECK`) vs. which are "expected, recoverable, handle it"
   (e.g. a card physically not being present).

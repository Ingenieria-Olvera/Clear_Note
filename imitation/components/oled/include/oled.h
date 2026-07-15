// oled.h — the PUBLIC interface for the fake SSD1306 OLED driver.
//
// This file is the "contract." Anything declared here is what other code
// (main.c, an app, whatever) is allowed to call. It should NOT expose:
//   - the exact command byte values the chip understands
//   - the SPI transaction details
//   - the init sequence
// Those all stay private, inside oled.c, where nobody outside this driver
// needs to know or care about them.
//
// Why a header at all, instead of just declaring everything in oled.c?
// Any .c file that wants to call oled_init() needs to know the FUNCTION
// SIGNATURE at compile time (what arguments, what return type) without
// needing the full implementation available. #include "oled.h" gives the
// compiler exactly that, and nothing more.

#pragma once   // stops this header from being pasted in twice if two files
               // both #include it — cheap insurance, standard practice

#include "esp_err.h"     // esp_err_t — ESP-IDF's standard "did this work" return type
#include "driver/gpio.h" // gpio_num_t — a type-safe pin number, instead of a bare int
#include "driver/spi_master.h" // spi_host_device_t — SPI2_HOST / SPI3_HOST

#ifdef __cplusplus
extern "C" {
#endif
// Why the extern "C" guard? This header is plain C, but ESP-IDF projects
// often mix .c and .cpp files (your own project does — Hardware_Designator.h
// gets #included from .cpp files). C++ mangles function names differently
// than C by default; this tells a C++ compiler "don't mangle these names,
// link against them the plain-C way" so a .cpp file can call into this
// .c-compiled driver without a linker error.

// ---------------------------------------------------------------------
// Config struct
// ---------------------------------------------------------------------
// Why a struct instead of oled_init(int cs, int dc, int rst, int clk, ...)?
// A long positional-argument list is easy to get wrong (swap two pins,
// the compiler won't catch it — they're all just ints) and hard to read
// at the call site. A struct is self-documenting: you set fields by name,
// order doesn't matter, and it's trivial to add a new field later (a new
// display variant needs one more setting) without breaking every existing
// call site.
typedef struct {
    spi_host_device_t spi_host; // which SPI peripheral this panel is wired to
                                 // (your board has two independent ones —
                                 //  SPI2_HOST / SPI3_HOST — pick whichever
                                 //  matches the physical wiring, see your
                                 //  own note that E-Ink lives on "the other"
                                 //  SPI controller from the SD/IO-expander bus)
    gpio_num_t pin_cs;   // chip select — this panel's "are you talking to me?" line
    gpio_num_t pin_dc;   // data/command — LOW = the next byte is a command,
                          //                HIGH = the next byte is pixel data
    gpio_num_t pin_rst;  // reset — pulsed low briefly at startup, per datasheet
    gpio_num_t pin_clk;  // SPI clock
    gpio_num_t pin_din;  // SPI data-in (ESP -> panel only — OLED has no MISO,
                          // it never talks back, same as your e-ink)
    int clock_speed_hz;  // how fast to drive the SPI clock; the datasheet
                          // specifies a MAXIMUM the chip can tolerate — going
                          // over that is a real, common cause of "garbage on
                          // screen" bugs, so this belongs in config, not a
                          // hardcoded magic number buried in oled.c
} oled_config_t;

// A width/height convenience — SSD1306 is a fixed 128x64 monochrome panel,
// but naming these instead of using bare numbers elsewhere in calling code
// makes the calling code self-explanatory.
#define OLED_WIDTH_PX  128
#define OLED_HEIGHT_PX 64

// One monochrome framebuffer's worth of bytes. SSD1306 packs 8 vertical
// pixels per byte ("page" addressing), which is why this isn't simply
// WIDTH * HEIGHT — it's WIDTH * HEIGHT / 8. You do NOT need to understand
// this packing to use the driver (that's the point of hiding it in .c) —
// you just need to know how big a buffer to allocate.
#define OLED_FRAMEBUFFER_SIZE (OLED_WIDTH_PX * OLED_HEIGHT_PX / 8)

// ---------------------------------------------------------------------
// Public functions — this is the entire "menu" of what this driver can do
// ---------------------------------------------------------------------

// Bring the panel up: configure GPIOs, attach to the SPI bus, reset the
// chip, and send its required power-on command sequence. Must be called
// once, before anything else in this file. Returns ESP_OK on success, or
// an esp_err_t describing what failed (e.g. bad SPI bus config) — the
// CALLER decides whether that failure is fatal (ESP_ERROR_CHECK) or
// recoverable, this function's job is only to report what happened.
esp_err_t oled_init(const oled_config_t *config);

// Push an entire framebuffer (OLED_FRAMEBUFFER_SIZE bytes) to the panel.
// This is the ONE call a higher-level "app" (a menu screen, a notes app)
// would actually use day to day — everything else in this driver exists
// to make this one call possible.
esp_err_t oled_write_buffer(const uint8_t *framebuffer);

// Clears the panel to all-off. Convenience wrapper — internally this is
// just oled_write_buffer() with a zeroed buffer, included here because
// "clear the screen" is common enough to deserve its own name.
esp_err_t oled_clear(void);

#ifdef __cplusplus
}
#endif

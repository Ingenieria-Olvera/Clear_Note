#pragma once // So that it doesn't repeat

// MENTOR NOTE [M1]: this include is the exact "welding the driver to the board" move we
// talked about — the driver shouldn't know the designators exist; it gets pins handed in
// through the config struct at the call site. (Bonus: this path won't even resolve from a
// component — components can't see into main/.) Ask yourself: which file NEEDS the real
// pin numbers? Only the one that fills in the config struct.
// #include "main/Hardware/Hardware_Designator.h"
#include "esp_err.h"           //  this is the normal did this work error
#include "driver/gpio.h"       // type safe pin mumber instead of bare int
#include "driver/spi_master.h" // SPI host device_t - SPI2_HOST / SPI3_HOST 
// I believe this is SPI3

#ifdef __cplusplus // We are saying that this is a c++ file
extern "C" {       // Yet we are saying to read it as if it were plain C as to not get mangled within stuff
#endif

/*
static const unsigned EINK_BS       = 4;
static const unsigned EINK_DC       = 48;
static const unsigned EINK_RST      = 47;
static const unsigned EINK_CSB      = 42;
static const unsigned EINK_SCL      = 38; // These two should be my other SCL and SDA communication channel
static const unsigned EINK_SDA      = 39;
*/

// Config Struct, 
// Essentially, this is the eink_init(int cs, int dc, int rst, etc)
// but since the complier wont catch if you assign dc as cs or anything, ew do names first

typedef struct {
    spi_host_device_t spi_host; // I think this is correct, have to double check with the connections and ESP32 Datasheets
    gpio_num_t pin_csb; // these can be put into any type of, 
                       // Remeber chip select is what tells this that it is talking to it
    gpio_num_t pin_dc; // Data command, - LOW = next byte is a command, HIGH = next byte is a pixel
    gpio_num_t pin_busy;
    gpio_num_t pin_rst; // rset -- pulsed low briefly at startup, per datasheet
    gpio_num_t pin_clk; // SPI Clock
    gpio_num_t pin_din; // SPI data in EINK_DATA


    int clock_speed_hz; // Specified by the data sheet
} eink_config_t;

// Sizing
// MENTOR NOTE [M2]: initialize.cpp says WIDTH 240 / HEIGHT 416 — the opposite of these.
// One of the two is rotated. Decide which orientation is "true" for the driver (usually
// the panel's native scan direction from the datasheet) and make the other file defer to
// this one. Also: your comment on line 54 mentions EINK_FRAMEBUFFER_SIZE but it isn't
// defined yet — check the datasheet for how many pixels pack into one byte (the OLED was
// 8; 1-bit e-ink is usually 8 too, but B/W/R panels can be 2 bits per pixel = 4).
#define EINK_WIDTH_PX  416
#define EINK_HEIGHT_PX 240

// E-INK Buffer

// The serial interface supports 8-bit mode. Data can be input/output by clocks while the chip is active (CSB =LOW)

esp_err_t eink_init(const eink_config_t *config); // I forgot but I think the *onfig the * means it is pointing to this whenever there is an error,
// And we labled the above as eink_config_t above
// MENTOR NOTE [M3]: not quite — the * has nothing to do with errors. `const eink_config_t
// *config` reads as: "config is the ADDRESS of an eink_config_t, and I promise only to
// read through it." The caller does eink_init(&cfg) — hands over the address instead of
// copying the whole struct. Errors travel separately, through the esp_err_t return value.
// (C Syntax Decoder doc, Part 2.6 — worth a re-read, this one has to become reflex.)

// This pushes a frambuffer (EINK_FRAMEBUFFER_SIZE) which a frame buffer that sends shit to things
// It is ONE call a higher-level "app" menu screen or notes app
// This again is mainly a driver to make this possible
esp_err_t eink_write_buffer(const uint8_t *framebuffer); //uint8 = 2^8 = 255
// uint8_t
// MENTOR NOTE [M4]: tiny correction — 2^8 = 256 VALUES, range 0 to 255. Off-by-ones like
// this matter the day you size a buffer. The real reason to use uint8_t here: it's exactly
// one byte, guaranteed, which is what the hardware moves. `int` guarantees no such thing.


// Clears the panel to all off, which just clears the whole screen, so maybe white? 
// This wouold just makesure everything again is clear if need be.
esp_err_t eink_clear(void);

// But ideally, I would want something that would be like es
// Because we are promosing everythin in the header will happen, maybe this isn't here, and can come up with something else later 
// esp_err_t eink_background_eixt(int);
// hopefully from a random n numbers I can choose one and itll go to the background that i want before powering off type thing.

#ifdef __cplusplus
}
#endif


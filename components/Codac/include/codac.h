// Again, this is where all the pin connection outlines is going to exist, reference the data shee

#pragma once // again this just runs once

#include "esp_err.h" // this is to say weather something is wrong or not I believe, or to flag it if it isn't implemented properly
#include "driver/gpio.h" // again pins
#include "driver/i2c_master.h" // again, this is I2C protocal, so unsure how it is different from SPI but yuh


/*
// AMP + CODAC
static const unsigned AMP_MCLK      = 15;
static const unsigned AMP_I2S_SCLK  = 16;
static const unsigned HP_CHECK      = 17;
static const unsigned AMP_CTRL_DATA = 8; // Double check on this one honestly, I kinda forgot this one, and we have data0 and stuff so little confused
static const unsigned AMP_CTRL_CLK  = 9;
static const unsigned AMP_I2S_LRCLK = 40;
static const unsigned AMP_I2S_DOUT  = 41; // Lowkey don't know what this is
*/
// MENTOR NOTE [M8]: missing the #ifdef __cplusplus / extern "C" guard you correctly wrote
// in eink.h — this header will break the moment a .cpp file includes it. Same in
// IO_Expander.h and sd_card.h. Copy the pattern from your own eink.h, both halves.
typedef struct
{ // AGAIN THIS IS A I2C ting
    i2c_host_device I2C_CON; //took a shot on this one,
    // MENTOR NOTE [M9]: honest shot, but `i2c_host_device` isn't a real type — the compiler
    // will say so. This connects to the shared-bus question in IO_Expander.h [M6]: if the
    // boot sequence owns the bus, what this struct needs is a bus handle and this chip's
    // I2C address, not raw sda/scl pins. Look at how YOUR e-ink config takes spi_host
    // (the bus, made elsewhere) rather than making the bus itself — same idea, I2C flavor.
    gpio_num_t pin_mclk; // master clock
    gpio_num_t pin_i2s_sclk; // bit clock
    gpio_num_t pin_hp_check; // id double check that this actually belongs in codac and not somewhere else
    gpio_num_t pin_ctrl_data; // recall that this is like the SDA
    gpio_num_t pin_ctrl_clk; // this should be SCL
    gpio_num_t pin_i2s_lrclk;
    gpio_num_t pin_i2s_dout; // Data out
    // Note that there isn't a data in, but wouldn't I want that so that I could change some things?
 
    /* data */
} amp_config_t;

// Ight the top part I feel pretty good about, now it is the thing forever
// Imma assume lowkey for all of these that a init, poweroff are going to be the
// main things

esp_err_t amp_init(const amp_config_t, *config); // again, we say that the intialization is all the pins connected, and we point it to config
// MENTOR NOTE [M10]: same comma bug as IO_Expander.h [M7] — `const amp_config_t *config`
// is one parameter, no comma. Also, small vocabulary thing before the name spreads through
// the whole codebase: the chip is a "codec" (COder-DECoder). "Codac" will haunt every
// grep, filename, and function name later — cheapest moment to rename it is now.

// I know there should be some other thigns, just don't know what
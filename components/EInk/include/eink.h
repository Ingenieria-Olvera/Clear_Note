#pragma once // So that it doesn't repeat

#include "main/Hardware/Hardware_Designator.h"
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
#define EINK_WIDTH_PX  416
#define EINK_HEIGHT_PX 240

// E-INK Buffer

// The serial interface supports 8-bit mode. Data can be input/output by clocks while the chip is active (CSB =LOW)

esp_err_t eink_init(const eink_config_t *config); // I forgot but I think the *onfig the * means it is pointing to this whenever there is an error, 
// And we labled the above as eink_config_t above

// This pushes a frambuffer (EINK_FRAMEBUFFER_SIZE) which a frame buffer that sends shit to things
// It is ONE call a higher-level "app" menu screen or notes app
// This again is mainly a driver to make this possible
esp_err_t eink_write_buffer(const uint8_t *framebuffer); //uint8 = 2^8 = 255
// uint8_t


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


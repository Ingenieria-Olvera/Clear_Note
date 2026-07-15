// imitation_main.c — shows how a boot sequence USES a driver module.
//
// This is the equivalent of your real initialize.cpp / main.c, scaled down
// to just this one fake peripheral. Notice how little this file knows: it
// builds a config struct from named pin constants, hands it to oled_init(),
// and checks the result. It has ZERO knowledge of SPI, command bytes, or
// the reset timing sequence — all of that is sealed inside oled.c. That
// separation is the entire payoff of the public/private split: THIS file
// stays short and readable no matter how complicated the driver internals
// get.

#include "oled.h"
#include "oled_designator.h"
#include "esp_log.h"

static const char *TAG = "imitation_main";

// Not the real app_main() — this project isn't wired into the build, see
// README.md. Named differently on purpose so it's obvious this isn't a
// second, competing entry point for your real project.
void imitation_app_main(void)
{
    oled_config_t cfg = {
        .spi_host = SPI2_HOST,     // pick whichever physical SPI peripheral
                                     // this panel is wired to — see the note
                                     // in oled_designator.h and your own
                                     // memory note about E-Ink living on
                                     // "the other" SPI controller from
                                     // SD/IO-expander
        .pin_cs  = IMIT_OLED_CS,
        .pin_dc  = IMIT_OLED_DC,
        .pin_rst = IMIT_OLED_RST,
        .pin_clk = IMIT_OLED_CLK,
        .pin_din = IMIT_OLED_DIN,
        .clock_speed_hz = 10 * 1000 * 1000, // 10 MHz — comfortably under
                                              // this fake chip's rated max;
                                              // your real panel's datasheet
                                              // will specify its own ceiling
    };

    // This is the ESP_ERROR_CHECK pattern from the architecture doc: init
    // failing here means the display is fundamentally unusable for the
    // rest of the program's life — there's no sensible "continue anyway"
    // path, so it's correct to abort with a clear diagnostic rather than
    // silently limp forward with a broken screen.
    ESP_ERROR_CHECK(oled_init(&cfg));

    ESP_ERROR_CHECK(oled_clear());
    ESP_LOGI(TAG, "fake oled cleared — if this were real hardware, you'd see a blank screen now");

    // A real app would build a framebuffer here (draw text, a bitmap,
    // whatever) and call oled_write_buffer(my_framebuffer). Left out
    // deliberately — framebuffer drawing (fonts, shapes) is a whole
    // separate concern from the driver itself, and mixing it into this
    // file would blur the exact boundary this example exists to show.
}

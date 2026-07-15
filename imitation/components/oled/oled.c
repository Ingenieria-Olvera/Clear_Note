// oled.c — the PRIVATE implementation of the fake SSD1306 driver.
//
// Nothing in this file is visible to code outside it EXCEPT the three
// functions declared in oled.h (oled_init, oled_write_buffer, oled_clear).
// Everything else here — the command byte values, the init sequence, the
// SPI transaction details — is a deliberate implementation detail. That's
// the whole point of the public/private split described in oled.h.

#include "oled.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h" // vTaskDelay — used during the RST pulse in oled_init()
#include "freertos/task.h"     // pdMS_TO_TICKS
#include <string.h>             // memset — used by oled_clear()

static const char *TAG = "oled";
// ESP-IDF logging convention: every file gets its own short "TAG" string,
// passed to ESP_LOGI/ESP_LOGE/etc. Lets you filter logs by subsystem at
// runtime instead of drowning in one undifferentiated stream — worth doing
// in every driver file you write, including your real ones.

// -----------------------------------------------------------------------
// Module-level state
// -----------------------------------------------------------------------
// Why static globals here, instead of passing a "handle" struct pointer
// into every function (the way spi_device_handle_t itself works)?
// This driver assumes exactly ONE physical OLED exists — true for your
// hardware (you have one e-ink panel, not several). For a single-instance
// peripheral, module-static state is a legitimate, common embedded pattern:
// it keeps every call site simpler (oled_write_buffer(buf) instead of
// oled_write_buffer(handle, buf)). The trade-off you're accepting is that
// this driver could never control a SECOND physical OLED without being
// rewritten — a trade worth making deliberately, not by accident. If you
// ever DO need multiple instances of the same peripheral type, that's the
// signal to switch to a handle-passed-explicitly pattern instead.
static spi_device_handle_t s_spi_handle;
static gpio_num_t s_pin_dc;   // stashed here because oled_send_command/
                               // oled_send_data need to toggle it, and
                               // they don't take the full config struct
static bool s_initialized = false;

// -----------------------------------------------------------------------
// Command opcodes — SSD1306 datasheet, section "Command Table"
// -----------------------------------------------------------------------
// These are PRIVATE on purpose. A caller of this driver should never need
// to know that "turn the display on" is the byte 0xAF — they call
// oled_init() and it happens. Keeping these out of the header is what lets
// you completely swap this out for a different OLED controller later
// (different opcodes) without changing a single line anywhere that USES
// this driver.
#define CMD_DISPLAY_OFF        0xAE
#define CMD_DISPLAY_ON         0xAF
#define CMD_SET_CONTRAST       0x81
#define CMD_NORMAL_DISPLAY     0xA6
#define CMD_SET_MULTIPLEX      0xA8
#define CMD_SET_DISPLAY_OFFSET 0xD3
#define CMD_SET_START_LINE     0x40
#define CMD_CHARGE_PUMP        0x8D
#define CMD_MEMORY_MODE        0x20
#define CMD_SEG_REMAP          0xA1
#define CMD_COM_SCAN_DEC       0xC8
#define CMD_SET_COM_PINS       0xDA
#define CMD_SET_PRECHARGE      0xD9
#define CMD_SET_VCOM_DETECT    0xDB
#define CMD_ENTIRE_DISPLAY_ON  0xA4

// -----------------------------------------------------------------------
// The two primitives everything else is built from
// -----------------------------------------------------------------------

// Send ONE command byte. On this class of chip, "command mode" vs.
// "data mode" is selected entirely by what level the DC pin is held at
// during the transfer — this is the mechanism your EINK_DC pin exists
// for too.
static esp_err_t oled_send_command(uint8_t cmd)
{
    gpio_set_level(s_pin_dc, 0); // DC low = "the next byte is a command"

    spi_transaction_t t = {
        .length = 8,        // length is in BITS, not bytes — one byte = 8 bits.
                             // This is a real, easy-to-miss gotcha in the
                             // ESP-IDF SPI API; forgetting this sends 1/8th
                             // of the data you meant to.
        .tx_buffer = &cmd,
    };
    // spi_device_transmit() is the BLOCKING call — it doesn't return until
    // the transfer is physically done. That's the right choice for a
    // single command byte during init; for pushing a whole framebuffer
    // repeatedly at high frame rates you'd eventually reach for the
    // queued/polling variants instead, but starting blocking-and-simple
    // is the correct first step, not a mistake to avoid.
    return spi_device_transmit(s_spi_handle, &t);
}

// Send N bytes of DATA (pixel data, not a command).
static esp_err_t oled_send_data(const uint8_t *data, size_t len)
{
    gpio_set_level(s_pin_dc, 1); // DC high = "the next bytes are data"

    spi_transaction_t t = {
        .length = len * 8, // again: bits, not bytes
        .tx_buffer = data,
    };
    return spi_device_transmit(s_spi_handle, &t);
}

// -----------------------------------------------------------------------
// oled_init()
// -----------------------------------------------------------------------
esp_err_t oled_init(const oled_config_t *config)
{
    if (s_initialized) {
        // Calling init twice is almost certainly a bug in the CALLER
        // (double-initializing the same physical bus/device), not a
        // situation to silently allow. Reporting it as an error here
        // is what lets that caller-side bug surface immediately instead
        // of manifesting later as confusing SPI behavior.
        ESP_LOGE(TAG, "oled_init called twice");
        return ESP_ERR_INVALID_STATE;
    }

    s_pin_dc = config->pin_dc;

    // --- Step 1: configure the GPIOs that are NOT part of the SPI bus ---
    // DC and RST are ordinary digital outputs we drive by hand — the SPI
    // driver has no idea they exist. CS, CLK, and DIN, by contrast, get
    // handed TO the SPI driver below and it manages them for us.
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << config->pin_dc) | (1ULL << config->pin_rst),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&io_conf);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "gpio_config failed: %s", esp_err_to_name(err));
        return err;
    }

    // --- Step 2: initialize the SPI BUS itself ---
    // NOTE the ordering warning from your own SD-card research: if this
    // OLED shared a bus with an SD card, the SD card would need to be
    // brought up AFTER every other device on that bus is attached (so
    // their CS lines are parked idle first). This fake OLED is assumed to
    // be alone on its bus, same as your real E-Ink is believed to be — so
    // that ordering rule doesn't apply here, but it's exactly the reasoning
    // you'll need to re-apply for sd.c and io_expander.c if they ever do
    // share a bus.
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = config->pin_din, // "MOSI" from the ESP's point of view
                                          // is DIN from the panel's point of
                                          // view — same wire, different name
                                          // depending which side you're
                                          // standing on
        .miso_io_num = -1, // -1 = "this signal doesn't exist" — correct here,
                            // this panel never sends data back to the ESP
        .sclk_io_num = config->pin_clk,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = OLED_FRAMEBUFFER_SIZE,
    };
    // SPI_DMA_CH_AUTO lets the driver pick a free DMA channel for us.
    // DMA matters once you're pushing a whole framebuffer at once — without
    // it, the CPU has to babysit every single byte of the transfer.
    err = spi_bus_initialize(config->spi_host, &bus_cfg, SPI_DMA_CH_AUTO);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "spi_bus_initialize failed: %s", esp_err_to_name(err));
        return err;
    }

    // --- Step 3: attach THIS device to that bus ---
    // A bus can have multiple devices; each gets its own spi_device_add
    // call with its own CS pin and clock speed. This is also the point
    // where, per your SD-card research, this device's CS line gets parked
    // to its idle (high) level automatically.
    spi_device_interface_config_t dev_cfg = {
        .clock_speed_hz = config->clock_speed_hz,
        .mode = 0, // SPI mode 0 — clock polarity/phase; SSD1306 datasheet
                   // specifies this, it's not a free choice
        .spics_io_num = config->pin_cs,
        .queue_size = 1, // how many transactions can be "in flight" queued
                          // at once; 1 is fine since we're using the
                          // blocking transmit call above, not the queued API
    };
    err = spi_bus_add_device(config->spi_host, &dev_cfg, &s_spi_handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "spi_bus_add_device failed: %s", esp_err_to_name(err));
        return err;
    }

    // --- Step 4: pulse RST, per the datasheet's power-on timing diagram ---
    // This is the part of a driver that's genuinely chip-specific and
    // exactly what you'll need to pull from YOUR e-ink datasheet's timing
    // diagram, not from this fake example's numbers.
    gpio_set_level(config->pin_rst, 1);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(config->pin_rst, 0); // hold reset low briefly
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(config->pin_rst, 1); // release
    vTaskDelay(pdMS_TO_TICKS(10));

    // --- Step 5: send the chip's required init command sequence ---
    // THIS is the part that's most worth studying closely once you're
    // doing this for real — every e-ink controller datasheet has an
    // equivalent table of "send these bytes, in this order, before the
    // panel will do anything." The ORDER matters; these aren't independent
    // settings, several depend on ones sent earlier.
    oled_send_command(CMD_DISPLAY_OFF);
    oled_send_command(CMD_SET_MULTIPLEX);
    oled_send_command(0x3F);              // multiplex ratio, tied to height
    oled_send_command(CMD_SET_DISPLAY_OFFSET);
    oled_send_command(0x00);
    oled_send_command(CMD_SET_START_LINE | 0x00);
    oled_send_command(CMD_CHARGE_PUMP);
    oled_send_command(0x14);              // enable internal charge pump
    oled_send_command(CMD_MEMORY_MODE);
    oled_send_command(0x00);              // horizontal addressing mode
    oled_send_command(CMD_SEG_REMAP);
    oled_send_command(CMD_COM_SCAN_DEC);
    oled_send_command(CMD_SET_COM_PINS);
    oled_send_command(0x12);
    oled_send_command(CMD_SET_CONTRAST);
    oled_send_command(0x7F);              // mid contrast
    oled_send_command(CMD_SET_PRECHARGE);
    oled_send_command(0xF1);
    oled_send_command(CMD_SET_VCOM_DETECT);
    oled_send_command(0x40);
    oled_send_command(CMD_ENTIRE_DISPLAY_ON);
    oled_send_command(CMD_NORMAL_DISPLAY);
    oled_send_command(CMD_DISPLAY_ON);

    s_initialized = true;
    ESP_LOGI(TAG, "oled init complete");
    return ESP_OK;
}

esp_err_t oled_write_buffer(const uint8_t *framebuffer)
{
    if (!s_initialized) {
        // Guard against "used before init" the same way oled_init() guards
        // against "init called twice" — both are caller mistakes this
        // function can catch cheaply instead of letting them cause a
        // confusing crash somewhere else.
        return ESP_ERR_INVALID_STATE;
    }
    return oled_send_data(framebuffer, OLED_FRAMEBUFFER_SIZE);
}

esp_err_t oled_clear(void)
{
    uint8_t blank[OLED_FRAMEBUFFER_SIZE];
    memset(blank, 0x00, sizeof(blank));
    return oled_write_buffer(blank);
}

#include "Hardware/Hardware_Designator.h"

SDSPI_DEVICE_CONFIG_DEFAULT;

// DOCUMENTS AND HELP
/* https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/sdspi_host.html
struct sdspi_device_config_t

    Extra configuration for SD SPI device.

    Public Members

    spi_host_device_t host_id

        SPI host to use, SPIx_HOST (see spi_types.h).

    gpio_num_t gpio_cs

        GPIO number of CS signal.

    gpio_num_t gpio_cd

        GPIO number of card detect signal.

    gpio_num_t gpio_wp

        GPIO number of write protect signal.

    gpio_num_t gpio_int

        GPIO number of interrupt line (input) for SDIO card.

    bool gpio_wp_polarity

        GPIO write protect polarity 0 means "active low", i.e. card is protected when the GPIO is low; 1 means "active high", i.e. card is protected when GPIO is high.

    uint16_t duty_cycle_pos

        Duty cycle of positive clock, in 1/256th increments (128 = 50%/50% duty). Setting this to 0 (=not setting it) is equivalent to setting this to 128.

    int8_t wait_for_miso

        Timeout value in the driver will be waiting for MISO to be high before sending commands. Possible values are the following: 0: default value (40ms); -1: no waiting (0ms); 1-127: timeout in ms; else: invalid value, default will be used. This can be used to speed up transactions in certain scenarios but should not be needed if correct pull-up resistors are used. Use with care on devices where multiple SPI slaves use the same SPI bus.


*/
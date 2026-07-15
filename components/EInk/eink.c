#include "eink.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"           // vTaskDelay - used during the RST pulse in eink_init(), 
#include "freertos/FreeRTOS.h" // pdMS_TO_TICKS, 
#include <string.h> //used by E-ink clear?

// everything gets its own short tag by subsystem so that when reviewing the logs you have an understanding as to what subsystem is and or affected things
static const char *TAG = "eink";

// MODULE LEVEL STATES


// Command Opcodes


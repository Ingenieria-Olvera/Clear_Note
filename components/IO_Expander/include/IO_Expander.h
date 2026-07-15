// I think this is pretty straight forward I2C
#pragma once

#include "main/Hardware/Hardware_Designator.h" // ADDING THIS HERE TO SEE IF YOU FLAG IT
#include "driver/gpio.h"
#include "driver/i2c_master.h" // again, I am choosing this because spi_master.h is what we preiviosuly use so it feels right


/*
// IO Expander
// This is an I^2 C which doesn't use serial clock but sum else right, nvrm I was wrong
// Everything here was wrong
static const unsigned IO_INT        = 7;
static const unsigned IO_SDA        = 8;
static const unsigned IO_SCL        = 9; 
*/
typedef struct 
{
  i2s_comm_mode_t int_fast32_t; // No clue, things lowkey popped up and I ran with it
  gpio_num_t pin_int;
  gpio_num_t pin_sda;
  gpio_num_t pin_scl;
} IO_Expander_t;

esp_err_t IO_Expander_init(const IO_Expander_t, *config);

// Same run in as last time

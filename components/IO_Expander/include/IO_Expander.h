// I think this is pretty straight forward I2C
#pragma once

// #include "main/Hardware/Hardware_Designator.h" ADDING THIS HERE TO SEE IF YOU FLAG IT
// MENTOR NOTE [M5]: FLAGGED. Nice try. Driver headers never include the designator file —
// pins arrive through the config struct, filled in by the boot sequence. Delete the line
// above (and the same one you snuck into eink.h, which I suspect was the sincere one).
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
  // MENTOR NOTE [M6]: this line is two TYPE names in a row and no field name — like writing
  // "resistor capacitor;" on a schematic. Every field is `type name;`. Also careful:
  // i2s (sound bus) ≠ i2c (control bus) — autocomplete loves swapping them on you.
  // Bigger question to sit with: this chip SHARES its I2C bus with the codec (pins 8/9).
  // If both drivers create the bus, the second one fails. So should either driver own
  // sda/scl pins at all — or should the boot sequence create the bus ONCE and hand each
  // driver a bus handle + that chip's I2C address? (Look up: i2c_master_bus_handle_t,
  // and find the PCA9555's 7-bit address in its datasheet — set by the A0/A1/A2 pins.)
  gpio_num_t pin_int;
  gpio_num_t pin_sda;
  gpio_num_t pin_scl;
} IO_Expander_t;

esp_err_t IO_Expander_init(const IO_Expander_t, *config);
// MENTOR NOTE [M7]: won't compile — that comma splits one parameter into two broken ones.
// `type *name` is ONE parameter (the * belongs to the declaration, no comma anywhere).
// Same bug exists in codac.h's amp_init. Compare character-by-character with eink_init's
// declaration, which you wrote correctly.

// Same run in as last time

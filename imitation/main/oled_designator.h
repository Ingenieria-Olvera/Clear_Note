// oled_designator.h — fake pin numbers for the imitation OLED.
//
// This mirrors the pattern already used in your real
// main/Hardware/Hardware_Designator.h: pin numbers as named constants in
// one place, instead of bare numbers scattered through driver code. That
// file already does the right thing here — this is just the same idea,
// applied to hardware that doesn't exist, so nothing here can ever
// conflict with a real pin assignment.
//
// Note the TYPE: gpio_num_t, not `static const unsigned` like your real
// file currently uses. Both compile and both work — but gpio_num_t is the
// type every ESP-IDF GPIO/SPI function actually expects, so using it here
// means the compiler will catch a real class of mistakes for free (e.g.
// accidentally passing a plain int that was never meant to be a pin number
// into a function expecting a pin) that `unsigned` cannot catch. Worth
// considering as a small upgrade to your real Hardware_Designator.h once
// the pin values themselves are finalized — not urgent, just a nudge.

#pragma once
#include "driver/gpio.h"

static const gpio_num_t IMIT_OLED_CS  = GPIO_NUM_10;
static const gpio_num_t IMIT_OLED_DC  = GPIO_NUM_11;
static const gpio_num_t IMIT_OLED_RST = GPIO_NUM_12;
static const gpio_num_t IMIT_OLED_CLK = GPIO_NUM_13;
static const gpio_num_t IMIT_OLED_DIN = GPIO_NUM_14;
// All fake. Do not wire anything to these. There is no OLED.

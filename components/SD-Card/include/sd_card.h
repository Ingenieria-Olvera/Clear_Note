//
#pragma once

#include "driver/gpio.h"
#include "driver/" //Honestly now that I am looking at this, I don't know how the information on the SD card is being sent
// Like I don;t know if it is SPI or I2C
// MENTOR NOTE [M11]: half-finished include (won't compile), but the QUESTION you wrote is
// the right one, and you already found the answer's address — that sdmmc doc link below.
// Your pin NAMES (CMD/CLK/DATA0/DATA3) are the tell: that's SDMMC wiring, the ESP32-S3's
// dedicated SD peripheral (no module needed — the S3 speaks it natively). Same pins CAN
// also run plain SPI mode (slower, simpler). Decide the mode first; it determines whether
// this struct's first field is an SPI host or an SDMMC slot, and which driver header goes
// up top. Not I2C, in any case.
/*
static const unsigned SD_CMD        = 11; // Command / Response
static const unsigned SD_CLK        = 12; // Clock
static const unsigned SD_DATA0      = 13; // Data Line Bit 0
static const unsigned SD_DATA3      = 14; // Card Detect / Data Line Bit 3
Lowkey unsure here, now I am double thinking weather I need a module to read the
SD card or if the ESP32 can handle that

#### POTENTIAL DRIVER #####
https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/storage/sdmmc.html

PIN SIGNAL NAME TYPE DESCRIPTION
1 DAT2 I/O/PP DATA LINE (BIT 2)
2 CD/DAT3 I/O/PP CARD DETECT / DATA LINE (BIT 3)
3 CMD PP COMMAND / RESPONSE
4 VDD S SUPPLY VOLTAGE
5 CLK I CLOCK
6 VSS S SUPPLY VOLTAGE GROUND
7 DAT0 I/O/PP DATA LINE (BIT 0)
8 DAT1 I/O/PP DATA LINE (BIT 1)
CD - - CARD DETECT SWITCH
WP - - SIDE SPRING
GND - - COVER GROUND
*/

typedef struct sd_card
{
  spi_bus_config_t spi_host; // unsure
  gpio_num_t pin_cmd;
  gpio_num_t pin_clk;
  gpio_num_t pin_data0;
  gpio_num_t pin_data3;
} sd_config_t;

// Again unsure, honestly really unsure with SD as a whole

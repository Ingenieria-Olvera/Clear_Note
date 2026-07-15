/*
I put .h so that I didn't forget it exists as a concept
But I think this is where I use it to define
unmutable aspects of code

/#############\
| CHEAT SHEET  |
\#############/


*/

// Imma need a cheat sheat of all my connections

// Recall static and const unchangable, unsigned, so positive ingeger only, and name of thing
// Also, AMP and IO have the same SDA and SCL management stuff, while E_INK is on its own with the esp32s other implementation of that so just something to note

// POWER
static const unsigned HALO_EFFECT = 18; // NOT TRUE, just a place holder
static const unsigned RST_PIN     = 2;
static const unsigned BOOT_PIN    = 0;
static const unsigned VOL_PIN     = 10;
static const unsigned ON_OFF_BTN  = 6;
static const unsigned BAT_VAL     = 46;

// IO Expander
// This is an I^2 C which doesn't use serial clock but sum else right, nvrm I was wrong
// Everything here was wrong
static const unsigned IO_INT        = 7;
static const unsigned IO_SDA        = 8;
static const unsigned IO_SCL        = 9; 

// SD CARD
// static const unsigned SD_SCL        = 24;
// static const unsigned SD_SDA        = 25; I don't think they have these lowkey, might be data 3 and 0
static const unsigned SD_CMD        = 11;
static const unsigned SD_CLK        = 12;
static const unsigned SD_DATA0      = 13;
static const unsigned SD_DATA3      = 14;

// EINK
static const unsigned EINK_BS       = 4;
static const unsigned EINK_DC       = 48;
static const unsigned EINK_RST      = 47;
static const unsigned EINK_CSB      = 42;
static const unsigned EINK_SCL      = 38; // These two should be my other SCL and SDA communication channel
static const unsigned EINK_SDA      = 39;

// AMP + CODAC
static const unsigned AMP_MCLK      = 15;
static const unsigned AMP_I2S_SCLK  = 16;
// static const unsigned AMP_SCL       = 21;
// static const unsigned AMP_SDA       = 24;
// Unsure how I got those two, as you will see in the code those shouldn't be like that.
static const unsigned HP_CHECK      = 17;
static const unsigned AMP_CTRL_DATA = 8; // Double check on this one honestly, I kinda forgot this one, and we have data0 and stuff so little confused
static const unsigned AMP_CTRL_CLK  = 9;
static const unsigned AMP_I2S_LRCLK = 40;
static const unsigned AMP_I2S_DOUT  = 41; // Lowkey don't know what this is

// USB_C 
static const unsigned USB_C_N       = 19;
static const unsigned USB_C_P       = 20;

// RX and TX Test Points
// Would these be analog? I think they would wouldn't they because we are simply reading the values of read and write to ensure things can boot up, they would be analog not sum else?
// MENTOR NOTE [M13]: digital, and you already use them every day without knowing it —
// GPIO43/44 are the S3's default UART0 TX/RX, the pins your boot logs and ESP_LOGI output
// leave the chip through. Your test points are a serial console tap. Wire a USB-UART
// adapter to them on the assembled board and you get logs even if USB is dead — that's
// why you put them there, and it was a good instinct.
static const unsigned TP_RX         = 43;
static const unsigned TP_TX         = 44; // I don't know what IO number this would be
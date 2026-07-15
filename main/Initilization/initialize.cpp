#include "Hardware/Hardware_Designator.h"
// #include "E_INK/eink.c"
#include "E_INK/eink.h"
// MENTOR NOTE [M12]: never #include a .c file — that pastes eink.c's entire body in here,
// so every function in it gets DEFINED twice (once here, once when eink.c compiles itself)
// and the linker dies with "multiple definition". You only ever include the .h; the linker
// connects the call to the one real definition. This is the declaration-vs-definition
// distinction doing real work (Decoder doc, Part 1). Also: the path is components/EInk/,
// not E_INK/ — but once CMake wiring is in (see review doc), it's just #include "eink.h".
// Basically every startup lives here as it is easier for me to recall



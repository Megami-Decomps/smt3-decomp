#include "frHelpTextStorage.h"

s8 frHelpText[256] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(frHelpTextBytes, frHelpText, 0x100);

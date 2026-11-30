#include "common.h"

/* Independent work buffer for the formatted event script path. */
char evtEventPackScriptPath[0x48] __attribute__((section(".bss")));

SIZE_CHECK(evtEventPackScriptPathBytes, evtEventPackScriptPath, 0x48);

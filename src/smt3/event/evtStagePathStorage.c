#include "common.h"

/* Script filename scratch for evtStartEvent. */
char evtStageScriptPath[0x40] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(evtStageScriptPathBytes, evtStageScriptPath, 0x40);

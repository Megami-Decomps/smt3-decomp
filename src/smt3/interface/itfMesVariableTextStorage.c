#include "itfMesVariableTextStorage.h"

char itfMesMngVarText[64] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(itfMesMngVarTextBytes, itfMesMngVarText, 0x40);

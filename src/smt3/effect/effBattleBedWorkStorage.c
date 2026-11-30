#include "common.h"

char effBedNameBuf[200] __attribute__((section(".bss"), aligned(8)));
u32 effBTLCutMaxTable[4] __attribute__((section(".bss"), aligned(8)));
char effBedSelectBuf[504] __attribute__((section(".bss"), aligned(8)));

SIZE_CHECK(effBedNameBufBytes, effBedNameBuf, 0xC8);
SIZE_CHECK(effBTLCutMaxTableBytes, effBTLCutMaxTable, 0x10);
SIZE_CHECK(effBedSelectBufBytes, effBedSelectBuf, 0x1F8);

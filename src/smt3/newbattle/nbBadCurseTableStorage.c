#include "common.h"

/* Each entry is the step number followed by its signed selection weight. */
s32 nbBadCurseTable[10][2] __attribute__((section(".bss")));

SIZE_CHECK(nbBadCurseTableBytes, nbBadCurseTable, 0x50);

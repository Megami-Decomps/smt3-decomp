#include "common.h"

/* Keep the vector array aligned for the graphics packet path. */
f32 effDebugTriPositions[4][4] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(effDebugTriPositionsBytes, effDebugTriPositions, 0x40);

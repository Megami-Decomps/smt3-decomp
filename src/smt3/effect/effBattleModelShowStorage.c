#include "common.h"

/* One queued show/hide command per battle formation slot. */
u8 effBTLModelShowFlag[32] __attribute__((section(".bss")));

SIZE_CHECK(effBTLModelShowFlagBytes, effBTLModelShowFlag, 0x20);

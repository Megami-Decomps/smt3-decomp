#include "common.h"

/* The battle sound loader reuses this buffer across its load requests. */
char nbMidiPath[0x40] __attribute__((section(".bss")));

SIZE_CHECK(nbMidiPathBytes, nbMidiPath, 0x40);

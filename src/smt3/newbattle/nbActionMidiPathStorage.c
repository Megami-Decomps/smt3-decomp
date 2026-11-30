#include "common.h"

/* This buffer is separate from the battle sound loader's path. */
char nbMidiPathBuf[0x40] __attribute__((section(".bss")));

SIZE_CHECK(nbMidiPathBufBytes, nbMidiPathBuf, 0x40);

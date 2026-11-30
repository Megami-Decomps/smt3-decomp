#include "pbMapStorage.h"

/* The main and menu loaders share this filename buffer. */
char pbMapPathBuf[0x40] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(PbMapPathBufferSize, char[0x40], 0x40);

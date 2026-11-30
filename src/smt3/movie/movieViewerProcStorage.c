#include "movieViewerStorage.h"

movieViewerProcWork_t movieViewerWork __attribute__((section(".bss")));

SIZE_CHECK(movieViewerWorkBytes, movieViewerWork, 0x14);

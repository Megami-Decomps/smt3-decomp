#include "movieViewerStorage.h"

movieViewerWork_t movieViewerDebugFlag __attribute__((section(".bss")));

SIZE_CHECK(movieViewerDebugFlagBytes, movieViewerDebugFlag, 0x50);

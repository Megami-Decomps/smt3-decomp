#include "common.h"

char nbCameraHelperViewerModeBuf[504] __attribute__((section(".bss"), aligned(8)));

SIZE_CHECK(nbCameraHelperViewerModeBufBytes, nbCameraHelperViewerModeBuf, 0x1F8);

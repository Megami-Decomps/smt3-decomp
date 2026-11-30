#include "mdlDebugData.h"

mdlDebugScale_t mdlDebugScaleWork __attribute__((section(".bss")));

SIZE_CHECK(mdlDebugScaleStorageSize, mdlDebugScale_t, 0xC);

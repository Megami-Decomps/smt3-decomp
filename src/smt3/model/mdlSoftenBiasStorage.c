#include "mdlDebugData.h"

mdlDebugOption_t softenBiasWork __attribute__((section(".bss")));

SIZE_CHECK(mdlSoftenBiasStorageSize, mdlDebugOption_t, 0x38);

#include "fldResolverResourceStorage.h"

char *fldResolverFL1Data[4] __attribute__((section(".bss"), aligned(4)));
sdfMemHandle_t *fldD3pHandle[4] __attribute__((section(".bss"), aligned(4)));
void *fldD3pData[4] __attribute__((section(".bss"), aligned(4)));

SIZE_CHECK(fldResolverFL1DataBytes, fldResolverFL1Data, 0x10);
SIZE_CHECK(fldD3pHandleBytes, fldD3pHandle, 0x10);
SIZE_CHECK(fldD3pDataBytes, fldD3pData, 0x10);

#include "mcCardStorage.h"

sdfMcCb_tag sdfMcCb[2] __attribute__((section(".bss")));

SIZE_CHECK(sdfMcCbPortBytes, sdfMcCb_tag, 0x28);
SIZE_CHECK(sdfMcCbBytes, sdfMcCb, 0x50);

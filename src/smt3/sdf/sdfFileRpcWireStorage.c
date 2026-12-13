#include "common.h"

/* Request storage registered with the file service. */
u8 sdfFileRpcRecvBuf[0x100] __attribute__((section(".bss"), aligned(64)));

/* The handler publishes and returns this single signed result word. */
s32 sdfFileRpcBuf[1] __attribute__((section(".bss")));

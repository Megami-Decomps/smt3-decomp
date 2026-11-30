#include "fileQueueStorage.h"

fileMngCb_tag fileQueueHead __attribute__((section(".bss")));

SIZE_CHECK(fileQueueHeadBytes, fileQueueHead, 0x40);

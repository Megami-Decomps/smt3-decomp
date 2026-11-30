#include "pbKeyStorage.h"

u8 keyAct[PB_KEY_MODE_COUNT * PB_KEY_ACTION_COUNT] __attribute__((section(".bss")));

SIZE_CHECK(PbKeyActionTableSize, keyAct, 0x14);

#include "nbStageState.h"

nbStageState_t nbStageState __attribute__((section(".bss")));

SIZE_CHECK(nbStageStateBytes, nbStageState, 0xC);

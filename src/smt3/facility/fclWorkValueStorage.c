#include "common.h"

/* Facility script work values, including full-width integer returns. */
s32 fclWorkValue[16] __attribute__((section(".bss")));

SIZE_CHECK(fclWorkValueBytes, fclWorkValue, 0x40);

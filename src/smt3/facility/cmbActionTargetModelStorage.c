#include "common.h"

/* Per-model blend amounts for the three action-model slots. */
f32 cmbActionTargetModel[3] __attribute__((section(".bss")));

SIZE_CHECK(cmbActionTargetModelBytes, cmbActionTargetModel, 0xC);

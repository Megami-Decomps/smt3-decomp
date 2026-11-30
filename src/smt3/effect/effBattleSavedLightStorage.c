#include "fldResourceLight.h"

/* Native VU copies use one full aligned vector for each snapshot. */
sdfVector4_t effBTLLastFormationPos __attribute__((section(".bss"), aligned(16)));
sdfVector4_t effBTLSavedParallelLight __attribute__((section(".bss"), aligned(16)));
sdfVector4_t effBTLSavedAmbientLight __attribute__((section(".bss"), aligned(16)));
fldResourceLight_t effBTLLightResource __attribute__((section(".bss")));

SIZE_CHECK(effBTLLastFormationPosBytes, effBTLLastFormationPos, 0x10);
SIZE_CHECK(effBTLSavedParallelLightBytes, effBTLSavedParallelLight, 0x10);
SIZE_CHECK(effBTLSavedAmbientLightBytes, effBTLSavedAmbientLight, 0x10);
SIZE_CHECK(effBTLLightResourceBytes, effBTLLightResource, 0x34);

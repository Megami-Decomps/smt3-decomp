#include "common.h"
#include "fldResourceLight.h"

f32 effBTLFieldColor[4] __attribute__((section(".bss"), aligned(16)));
f32 effBTLSavedLight1[4] __attribute__((section(".bss"), aligned(16)));
f32 effBTLSavedLight0[4] __attribute__((section(".bss"), aligned(16)));
f32 effBTLSavedAmbient[4] __attribute__((section(".bss"), aligned(16)));
fldResourceLight_t effBTLFieldLight __attribute__((section(".bss"), aligned(16)));
f32 effBTLFieldLightAnimAxis[4] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(effBTLFieldColorBytes, effBTLFieldColor, 0x10);
SIZE_CHECK(effBTLSavedLight1Bytes, effBTLSavedLight1, 0x10);
SIZE_CHECK(effBTLSavedLight0Bytes, effBTLSavedLight0, 0x10);
SIZE_CHECK(effBTLSavedAmbientBytes, effBTLSavedAmbient, 0x10);
SIZE_CHECK(effBTLFieldLightBytes, effBTLFieldLight, 0x34);
SIZE_CHECK(effBTLFieldLightAnimAxisBytes, effBTLFieldLightAnimAxis, 0x10);

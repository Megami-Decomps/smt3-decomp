#include "common.h"

f32 effMagaSavedViewTarget[4] __attribute__((section(".bss"), aligned(16)));
f32 effMagaSavedViewEye[4] __attribute__((section(".bss"), aligned(16)));
f32 effMagaSavedViewDown[4] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(effMagaSavedViewTargetBytes, effMagaSavedViewTarget, 0x10);
SIZE_CHECK(effMagaSavedViewEyeBytes, effMagaSavedViewEye, 0x10);
SIZE_CHECK(effMagaSavedViewDownBytes, effMagaSavedViewDown, 0x10);

#include "kernel_blur_storage.h"

/* Current solid-filter interpolation output. */
dds3Effect_Filter_t dds3BlurParam __attribute__((section(".bss")));

SIZE_CHECK(dds3BlurParamBytes, dds3Effect_Filter_t, 0x18);

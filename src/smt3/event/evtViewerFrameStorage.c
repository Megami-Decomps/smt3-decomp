#include "evtViewerFrameStorage.h"

/* Independent, quadword-aligned interpolation outputs for the event viewer.
 * Their alignment padding is not part of the parameter types. */
/* The interpolation helper writes all three vectors through one float array. */
f32 evtViewerLightParam[12] __attribute__((section(".bss"), aligned(16)));
evtBlendVecColor_t evtViewerFogParam __attribute__((section(".bss"), aligned(16)));
dds3Effect_Blur_t evtViewerBlurParam __attribute__((section(".bss"), aligned(16)));
dds3Effect_PartialMultiBlurParam_t evtViewerMultiBlurParam __attribute__((section(".bss"), aligned(16)));
dds3Effect_Filter_t evtViewerFilterParam __attribute__((section(".bss"), aligned(16)));
dds3Effect_PartialMultiFilterParam_t evtViewerMultiFilterParam __attribute__((section(".bss"), aligned(16)));
dds3Effect_DistortionBlurParam_t evtViewerDistBlurParam __attribute__((section(".bss"), aligned(16)));
dds3Effect_RippleBlurParam_t evtViewerRippleBlurParam __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(evtViewerLightParamBytes, evtViewerLightParam, 0x30);
SIZE_CHECK(evtViewerFogParamBytes, evtBlendVecColor_t, 0x14);
SIZE_CHECK(evtViewerBlurParamBytes, dds3Effect_Blur_t, 0x28);
SIZE_CHECK(evtViewerMultiBlurParamBytes, dds3Effect_PartialMultiBlurParam_t, 0x2C);
SIZE_CHECK(evtViewerFilterParamBytes, dds3Effect_Filter_t, 0x18);
SIZE_CHECK(evtViewerMultiFilterParamBytes, dds3Effect_PartialMultiFilterParam_t, 0x24);
SIZE_CHECK(evtViewerDistBlurParamBytes, dds3Effect_DistortionBlurParam_t, 0x2C);
SIZE_CHECK(evtViewerRippleBlurParamBytes, dds3Effect_RippleBlurParam_t, 0x2C);

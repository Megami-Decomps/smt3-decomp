#ifndef EVT_VIEWER_FRAME_STORAGE_H
#define EVT_VIEWER_FRAME_STORAGE_H

#include "effect.h"
#include "event.h"

extern f32 evtViewerLightParam[12];
extern evtBlendVecColor_t evtViewerFogParam;
extern dds3Effect_Blur_t evtViewerBlurParam;
extern dds3Effect_PartialMultiBlurParam_t evtViewerMultiBlurParam;
extern dds3Effect_Filter_t evtViewerFilterParam;
extern dds3Effect_PartialMultiFilterParam_t evtViewerMultiFilterParam;
extern dds3Effect_DistortionBlurParam_t evtViewerDistBlurParam;
extern dds3Effect_RippleBlurParam_t evtViewerRippleBlurParam;

#endif

#ifndef NB_CAMERA_SKILL_STORAGE_H
#define NB_CAMERA_SKILL_STORAGE_H

#include "common.h"

/* The per-shot parameters the nbCameraShot_*_Set2 family reads; 0x30 on the
 * stack at every call site. */
typedef struct nbCameraSkillInfo_t {
    u32 shot_1;
    u32 shot_23;
    f32 angleH;
    f32 angleW;
    f32 HeightMin;
    f32 WidthMin;
    u32 ptr_1;
    u32 ptr23;
    u32 anim;
    u8 pad24[0xC];
} nbCameraSkillInfo_t;

extern u128 nbCameraAnalyzeVec;
extern nbCameraSkillInfo_t nbCameraSkillNBSInfo;
extern u128 nbCameraCut1EnemyVec;

#endif

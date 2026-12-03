#include "common.h"
#include "sdfFrame.h"
#include "newbattle.h"
#include "kernel.h"
#include "ps2asm.h"
#include "nb.h"
#include "model.h"
#include "motion.h"
#include "effect.h"

/* 128-byte party records; this unit only reads the formation index. */


extern s8 nbCameraPressRunFlag;

extern u32 nbCameraPressThrough;

extern u32 nbCameraPressFrame;

/* Native 0x28-byte inline blur parameter bodies, corroborated by the HD
 * player/enemy blur names. Access the primary abgr member, not a scalar
 * array: this lets ee-gcc keep the independent frame reload before the store. */
extern dds3Effect_Blur_t nbCameraPressBlurBit8Clear;

extern dds3Effect_Blur_t nbCameraPressBlurBit8Set;

extern nbMainProcessData_t *nbGetMainProcessData(void);

extern u32 effColorBlend(u32 abgr0, u32 abgr1, f32 rate);

void nbCameraPressProcessRun(void)
{
    nbMainProcessData_t *data;
    dds3Effect_Blur_t *target;
    s32 frame;
    f32 rate;

    if (nbCameraPressRunFlag != 0) {
        data = nbGetMainProcessData();
        if (data != NULL) {
            if (nbCameraPressFrame < SDF_FRAMES(0xA)) {
                frame = SDF_FRAME_TICK(nbCameraPressFrame);
                if ((data->stat & 8) != 0) {
                    target = &nbCameraPressBlurBit8Set;
                } else {
                    target = &nbCameraPressBlurBit8Clear;
                }
                if (frame < 3) {
                    rate = frame / 3.0f;
                } else if (0xA - frame < 4) {
                    rate = (0xA - frame) / 3.0f;
                } else {
                    rate = 1.0f;
                }
                target->abgr = effColorBlend(0x808080, 0x60808080, rate);
            }
            frame = nbCameraPressFrame + 1;
            nbCameraPressFrame = frame;
            if (frame >= SDF_FRAMES(0x15)) {
                nbCameraPressRunFlag = FALSE;
            }
        }
    }
}


/* The zero-through branch is a local block of this routine. */
void nbCameraPressProcessInit(void)
{
    u32 through = nbCameraPressThrough;
    if (through) {
        nbCameraPressRunFlag = FALSE;
        nbCameraPressThrough = FALSE;
        nbCameraPressFrame = SDF_FRAMES(100);
        return;
    }
    nbCameraPressFrame = 0;
    nbCameraPressRunFlag = TRUE;
}

s32 nbCameraPressProcessCheckRun(void)
{
    return nbCameraPressRunFlag;
}

s32 nbCameraPressProcessGetFrame(void)
{
    return nbCameraPressFrame;
}

void nbCameraPressProcessThrough(void)
{
    nbCameraPressThrough = TRUE;
}

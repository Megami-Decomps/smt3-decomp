#ifndef NB_STAGE_STATE_H
#define NB_STAGE_STATE_H

#include "common.h"

/* One object: StageData is its byte at +1 and nbStageParam its word at +8. */
typedef struct nbStageState_t {
    u8 stat;
    u8 data;
    u8 pad02[2];
    s16 major;
    u16 minor;
    u32 param;
} nbStageState_t;

extern nbStageState_t nbStageState;

#endif

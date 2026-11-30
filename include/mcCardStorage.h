#ifndef MC_CARD_STORAGE_H
#define MC_CARD_STORAGE_H

#include "common.h"

/* One control block per port. */
typedef struct
{
    s32 syncResult;
    s32 type;
    s32 free;
    s32 format;
    u8 retry;
    u8 fileInfoReady;
    u8 cardStat;
    s8 slotIndex;
    u32 slotFlags[5];
} sdfMcCb_tag;

extern sdfMcCb_tag sdfMcCb[];

#endif

#ifndef MOVIE_VIEWER_STORAGE_H
#define MOVIE_VIEWER_STORAGE_H

#include "common.h"
#include "libsdf.h"

/* The viewer's memory window: one word and one 0x40-byte block, each copied
 * from its source address when its pending flag is set. */
typedef struct
{
    /* 0x00 */ u8 started;
    /* 0x01 */ u8 cursor;
    /* 0x02 */ u8 wordPending;
    /* 0x03 */ u8 blockPending;
    /* 0x04 */ u32 regAddr;
    /* 0x08 */ u8 *buffer;
    /* 0x0C */ s32 word;
    /* 0x10 */ u8 block[0x40];
} movieViewerWork_t;

extern movieViewerWork_t movieViewerDebugFlag;

struct movieViewerChip_t;

/* Playback process state and the directory list that supplies its choices. */
typedef struct
{
    /* 0x00 */ void *proc;
    /* 0x04 */ struct movieViewerChip_t *chip;
    /* 0x08 */ s16 scrollTop;
    /* 0x0A */ s16 cursor;
    /* 0x0C */ s16 count;
    /* 0x0E */ s8 playing;
    /* 0x0F */ s8 unk_0F;
    /* 0x10 */ sdfDrawTag_t *tag;
} movieViewerProcWork_t;

extern movieViewerProcWork_t movieViewerWork;

#endif

#ifndef FILE_QUEUE_STORAGE_H
#define FILE_QUEUE_STORAGE_H

#include "fileManager.h"

struct fileTransferJob;
struct pacFileRequest;

typedef struct fileSlot {
    /* 0x0 */ u32 size;
    /* 0x4 */ fileRequest_t *req;
} fileSlot_t;

typedef struct fileQueue {
    /* 0x00 */ s32 semaId;
    /* 0x04 */ u8 index;
    /* 0x05 */ u8 readIndex;
    /* 0x06 */ u8 activeCount;
    /* 0x07 */ u8 freeCount;
    /* 0x08 */ fileRequest_t *queue;
    /* 0x0C */ fileRequest_t *queueTail;
    /* 0x10 */ struct fileTransferJob *endCallbackLink;
    /* 0x14 */ struct pacFileRequest *pacEndCallbackLink;
    /* 0x18 */ fileRequest_t *closeLink;
    /* 0x1C */ u8 *buffer;
    /* 0x20 */ fileSlot_t data[4];
} fileMngCb_tag;


extern fileMngCb_tag fileQueueHead;

#endif

#ifndef PB_BLOCK_GROUP_H
#define PB_BLOCK_GROUP_H

#include "sdf_types.h"
#include "sdf_resource.h"

typedef struct
{
    u16 kind;
    s16 x, y;
    u16 outline_num;
    u8 reserved08[8];
    f32 outlineVertices[8][4];
} pbBlockEntry_t;

typedef struct
{
    s32 value;
    u16 grpID;
    u16 num;
    u8 unk08[8];
    u16 kind;
    s16 cellX, cellY;
    u8 unk16[0x8A];
    sdfMemHandle_t *blockMem;
    /* Unrecovered bytes between the allocation handle and locked block pointer. */
    u8 blockStorageGap[0xC];
    pbBlockEntry_t *blk;
    union {
        sdfVector4_t rotation;
        struct { f32 rotationX, rot, rotationZ; u8 reservedC0[4]; };
    };
    sdfVector3_t position;
    u8 reservedD0[4];
    u32 colors[8];
    u8 reservedF4[0xC];
} pbGroupData_t;

/* The block database owns 64 group pointers between count and material. */
typedef struct {
    u32 count;
    pbGroupData_t *entry[0x40];
    sdfMat_t *mat;
} pbBlockDB_t;

void *pbFindGroupEntry(pbBlockDB_t *db, u32 group);
void pbFreeGroupEntry(pbGroupData_t *entry);
void pbRebuildOutline(pbGroupData_t *group);

#endif

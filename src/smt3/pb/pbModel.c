#include "common.h"
#include "pbRecord.h"
#include "kernel.h"
#include "libsdf.h"
#include "scr.h"
#include "model.h"
#include "draw3d.h"
#include "ps2asm.h"

typedef struct pbProcHandle_t pbProcHandle_t;

typedef struct { s32 value; } pbPanelValue_t;

typedef struct { s32 code, unk04, timer; } pbErrorWork_t;

typedef struct pbGroupDB_t pbGroupDB_t;

typedef struct
{
    s32 flg;
    s16 x, y;
    s32 dir;
    u8 dmy[4];
    sdfVector4_t pos;
    union { s32 field; mdlObj_t *model; };
} pbMyChar_t;

typedef struct
{
    s32 pcharNum;
    u8 unk004[0x14];
    s16 exitX, exitY;
    u16 map[20][20];
    s32 charIndex;
    void *baseTex;
    void *tex344, *tex348, *tex34C;
    sdfMemHandle_t *mapData;
    u8 *giveupScript;
    s16 level, stage;
    u8 unk35C[4];
    s32 menuState;
    struct pbProcHandle_t *helpProc;
    u8 reserved368[4];
    s32 drawCount;
} pbMapWork_t;

typedef struct { u8 unk00[4]; u16 group; } pbGroupEntry_t;

struct pbGroupDB_t { u32 count; pbGroupEntry_t *entry[1]; };

typedef struct
{
    s32 flg;
    union { s32 value; struct { s16 unk04, unk06; }; };
    sdfMat_t *mat;
} pbExit_t;

typedef struct { f32 scale; u8 unk04[0xC]; sdfVector4_t eye, target; } pbViewCamWork_t;

typedef struct { u8 unk00[8]; s32 modelIndex; } pbPanelModel_t;

typedef struct { s32 value; u8 unk04[0xC0]; f32 x, y, z; } pbGroupData_t;

typedef struct { s16 index; u16 step; u8 unk04[4]; pbGroupData_t *block; } pbRoundBlock_t;

typedef struct { sdfVector4_t v[4]; } pbMatrix_t;
typedef struct QWORD_ALIGNED { sdfVector3_t xyz; f32 w; } pbPosition4_t;

typedef struct { u32 count; pbGroupEntry_t *entry[0x40]; sdfMat_t *mat; } pbBlockDB_t;


/* Common panel work header: its constructor installs process and data links. */
struct pbProcHandle_t
{
    dds3ProcessID_t *id;
    union { u32 flags; struct { u16 unk04, state; }; };
    s16 x, y;
    union { pbPanelValue_t *value; pbGroupDB_t *groupDB; pbMyChar_t *chara;
            pbRecord_t *record; pbExit_t *mat; pbBlockDB_t *blockDB;
            pbPanelModel_t *model; pbRoundBlock_t *round; pbErrorWork_t *error;
            pbViewCamWork_t *viewCam; } data;
};

extern void mdlSetPosition(mdlObj_t *aHandle);

extern void mdlSetRotate(mdlObj_t *aHandle);

extern void FromEuler(f32 x, f32 y, f32 z);

extern void sdfChipFreeDelayedDirect(void *aPtr);

extern pbMapWork_t *pbMapWork;

extern pbProcHandle_t *record;

extern void sdfMatFreeDelayed(sdfMat_t *aMat);

extern sdfMat_t *sdfMatNew(void);

extern void sdfMatSetTex(sdfMat_t *aMat, void *aTex);

extern void pbBuildMapBaseVerts(pbProcHandle_t *panel);

extern pbProcHandle_t *blockDB;

extern sdfVector4_t pbMapBaseNormals[], pbMapBaseVerts[], pbMapSideNormals[];
typedef struct QWORD_ALIGNED { f32 component[4]; } pbMapVertex_t;
extern pbMapVertex_t pbMapCubeVerts[];

extern u8 pbMapCubeIndex[];

extern s32 pb_draw_mapbase_Process(dds3ProcessID_t *id);

extern void pb_draw_mapbase_Shutdown(dds3ProcessID_t *id);

extern s32 pb_draw_exit_Process(dds3ProcessID_t *id);

extern void pb_draw_exit_Shutdown(dds3ProcessID_t *id);

extern void pbInitMapBaseMat(pbProcHandle_t *panel);

extern void pbSetModelRotate(mdlObj_t *model, f32 x, f32 y, f32 z);

extern void SetRotateMatrixXYZ(sdfVector4_t *aAngles);

extern void StoreMatrix(pbMatrix_t *aMatrix);

extern void LoadMatrix(pbMatrix_t *aMatrix);

extern void sdf3DPrimLinkTm(void *aTag, s32 aAllocator);

extern void func_001D2D00(pbProcHandle_t *panel, s32 arg);

extern f32 pbPanelAngleTable[];

extern u32 pbMyCharacterDispStat(pbProcHandle_t *p);

extern s32 (*pbMapCallbacks[])(s16 x, s16 y, s32 mode);

extern s32 sdfGrAllocPacketBuff(s32 size);

extern void sdfDrawTagInit(sdfDrawTag_t *tag);

extern void sdf3DPrimLinkMat(sdfDrawTag_t *tag, sdfMat_t *mat,
                             s32 (*allocator)(s32));

extern sdfGrOt_t sdfGrOtTable[85];

extern s32 pbDrawMapBlock(s32 x, s32 y, s32 flags, s32 special,
                          sdfDrawTag_t *tag);

void pbSetModelPos(mdlObj_t *aHandle, const f32 *pos) {
    SDF_VU0_LOADVECTOR(pos);
    mdlSetPosition(aHandle);
}

#ifdef NON_MATCHING
extern void mdlGetRotate(mdlObj_t *aHandle);
#endif

void pb_1D2B18(mdlObj_t *model, sdfVector4_t *rot) {
    mdlGetRotate(model);
    SDF_VU0_STOREVECTOR(rot);
}

void pbSetModelRotate(mdlObj_t *model, f32 x, f32 y, f32 z) {
    FromEuler(x, y, z);
    mdlSetRotate(model);
}

void func_001D2B68(void) {
}

void func_001D2B70(void) {
}

extern void *sdfChipAllocDirect(s32 size);
extern void *memset(void *dst, s32 value, size_t size);
extern dds3ProcessID_t *dds3StartProcess(char *name, u32 priority, s32 startTimer,
    s32 shutdownTimer, dds3ProcessFunc_t process, dds3ProcessFunc_t shutdown, void *data);
extern void dds3LinkProcess(dds3ProcessID_t *parent, dds3ProcessID_t *target);
extern void dds3SetProcessData(dds3ProcessID_t *id, void *data);
extern s32 pb_draw_mycharacter_Process(dds3ProcessID_t *id);
extern void pb_draw_mycharacter_Shutdown(dds3ProcessID_t *id);
extern mdlObj_t *mdlLoad(u32 major, u32 minor);
extern void mdlLoopMotion(mdlObj_t *model, s32 group, s32 number);
extern void mdlSetScale(mdlObj_t *model);
extern const sdfVector4Unaligned_t pbMyCharScale;
extern char pbDrawMyCharacterProcName[];

/* The USA constructor ignores the color and motion arguments supplied by its caller. */
pbProcHandle_t *pbInitMyCharacterDraw(pbProcHandle_t *parent, u32 color, u32 motion)
{
    /* Only the bare-address VU0 load observes this scale vector. */
    volatile sdfVector4_t scale __attribute__((aligned(16))) = pbMyCharScale;
    pbProcHandle_t *panel;
    pbMyChar_t *chara;

    panel = sdfChipAllocDirect(sizeof(*panel));
    panel->id = dds3StartProcess(pbDrawMyCharacterProcName, 0x2AFD, 1, 1,
        pb_draw_mycharacter_Process, (dds3ProcessFunc_t)pb_draw_mycharacter_Shutdown, NULL);
    if (parent != NULL) {
        dds3LinkProcess(parent->id, panel->id);
    }
    panel->flags = 0x10000;
    panel->data.chara = sdfChipAllocDirect(sizeof(*chara));
    chara = panel->data.chara;
    memset(chara, 0, sizeof(*chara));
    dds3SetProcessData(panel->id, panel);
    chara->flg = 1;
    chara->y = 0;
    chara->x = 0;
    chara->dir = -1;
    chara->pos.x = -380.0f;
    chara->pos.z = -380.0f;
    chara->pos.w = 1.0f;
    chara->model = mdlLoad(6, 0x150);
    mdlLoopMotion(chara->model, 0, 0);
    SDF_VU0_LOADVECTOR(&scale);
    mdlSetScale(chara->model);
    return panel;
}

s32 pbGetPanelField(pbProcHandle_t *panel) {
    pbMyChar_t *chara = panel->data.chara;
    s32 ret = 0;
    if (panel != NULL) {
        ret = chara->field;
    }
    return ret;
}

u32 pbMyCharacterDispStat(pbProcHandle_t *p) {
    pbMyChar_t *chara = p->data.chara;
    u32 ret = 0;
    if (p != NULL) {
        ret = chara->flg;
    }
    return ret;
}

void pbSetPanelValue(pbProcHandle_t *panel, s8 value) {
    pbPanelValue_t *v = panel->data.value;
    if (panel != NULL) {
        v->value = value;
    }
}

void func_001D2D00(pbProcHandle_t *panel, s32 arg) {
}

void pbChangeMotion(void) {
}

s32 pb_1D2D10(void) {
    return 0;
}

void pbMoveMyCharcter(pbProcHandle_t *p, f32 x, f32 y) {
    pbMyChar_t *chara = p->data.chara;
    if (p != NULL) {
        chara->pos.x += x;
        chara->pos.z += y;
    }
}

void pbMoveMyCharcter2(pbProcHandle_t *p, s16 x, s16 y) {
    pbMyChar_t *chara = p->data.chara;
    if (p != NULL) {
        chara->x = x + chara->x;
        chara->y = y + chara->y;
    }
}

void pbGetCellY(pbProcHandle_t *panel, s16 cx, s16 cy) {
    pbMyChar_t *chara = panel->data.chara;
    if (panel != NULL) {
        chara->x = cx;
        chara->y = cy;
        chara->pos.x = cx * 40 - 380;
        chara->pos.z = cy * 40 - 380;
    }
}

void pbGetMyCharcterPos(pbProcHandle_t *p, sdfVector4_t *pos) {
    pbMyChar_t *chara = p->data.chara;
    if (p != NULL) {
        SDF_VU0_COPYVECTOR(pos, &chara->pos);
    }
}

void pbGetMyCharcterPos2(pbProcHandle_t *p, s16 *x, s16 *y) {
    pbMyChar_t *chara = p->data.chara;
    if (p != NULL) {
        *x = chara->x;
        *y = chara->y;
    }
}

s32 pbGetMyCharcterRot(pbProcHandle_t *p) {
    pbMyChar_t *chara = p->data.chara;
    s32 ret = -1;
    if (p != NULL) {
        ret = chara->dir;
    }
    return ret;
}


void pbSetPanelModel(pbProcHandle_t *panel, s32 index) {
    pbMyChar_t *chara = panel->data.chara;
    if (panel != NULL) {
        pbSetModelRotate(EE_ADDR_AS(mdlObj_t *, pbGetPanelField(panel)), 0.0f, pbPanelAngleTable[index], 0.0f);
        chara->dir = index;
    }
}


extern sdfVector4Unaligned_t pbExitRotation;
extern const f64 D_00535C80[];
extern f32 D_0054E2AC, D_0054E2B0, D_0054E2B4, D_0054E2B8;
extern void pbSetPrimMatrix(sdfVector4_t *rotation, const sdfVector3_t *position, void *packet);
extern s32 pbDrawMapPolyTransformed(sdfVector4_t *base, u8 drawFlags,
                                    s32 special, sdfDrawTag_t *tag);

s32 pb_draw_exit_Process(dds3ProcessID_t *id)
{
    pbProcHandle_t *panel = id->workdata;
    pbExit_t *work = panel->data.mat;
    pbPosition4_t position;
    sdfVector4_t vertices;
    sdfDrawTag_t *tag;
    sdfGrOt_t *ot;
    f32 angle;

    memset(&position, 0, sizeof(position));
    memset(&vertices, 0, sizeof(vertices));
    switch (panel->state) {
    case 1:
        if (panel != NULL) {
            panel->flags = 0;
        }
        break;
    case 5:
        return -1;
    }
    if (work->flg != 0) {
        tag = EE_ADDR_AS(sdfDrawTag_t *, sdfGrAllocPacketBuff(0x20));
        sdfDrawTagInit(tag);
        sdf3DPrimLinkMat(tag, work->mat, NULL);
        angle = (f64)pbExitRotation.y + 0.02;
        pbExitRotation.y = angle;
        if (3.141592503f < angle) {
            pbExitRotation.y = angle - 6.28318500518798828125f;
        } else if (angle < -3.141592503f) {
            pbExitRotation.y = angle + 6.28318500518798828125f;
        }
        position.xyz.x = panel->x * 40 - 380;
        position.xyz.y = -20.0f;
        position.xyz.z = panel->y * 40 - 380;
        pbSetPrimMatrix(&pbExitRotation, &position.xyz, tag);
        pbDrawMapPolyTransformed(&vertices, 0x1F, 6, tag);
        ot = &sdfGrOtTable[40];
        ot->regFunc(ot, tag);
    }
    return 0;
}

void pb_draw_exit_Shutdown(dds3ProcessID_t *id) {
    pbProcHandle_t *panel = id->workdata;
    pbExit_t *work = panel->data.mat;
    sdfMatFreeDelayed(work->mat);
    sdfChipFreeDelayedDirect(work);
    sdfChipFreeDelayedDirect(panel);
}

/* Exact native map draw; see docs/matching/pb/pbModel.md. */
s32 pb_draw_mapbase_Process(dds3ProcessID_t *id)
{
    s32 (*callbacks[2])(s16 x, s16 y, s32 mode);
    /* Reconstruction aid: this real panel address lives only through the
     * initial dispatch, before the first call, and uses native $4. */
    FAKEMATCH_ASM_REG(pbProcHandle_t *, panel, "$4");
    pbExit_t *work;
    sdfDrawTag_t *tag;
    sdfGrOt_t *ot;
    s32 callbackResult = 0x1F;
    s32 row;
    u16 state;

    __builtin_memcpy(callbacks, pbMapCallbacks, sizeof(callbacks));
    panel = id->workdata;
    state = panel->state;
    work = panel->data.mat;

    switch (state) {
    case 1:
        if (panel != NULL) {
            panel->flags = 0;
        }
        break;
    case 5:
        return -1;
    }

    tag = EE_ADDR_AS(sdfDrawTag_t *, sdfGrAllocPacketBuff(0x20));
    sdfDrawTagInit(tag);
    sdf3DPrimLinkMat(tag, work->mat, NULL);

    for (row = 0; row < 20; row++) {
        s32 col;
        for (col = 0; col < 20; col++) {
            u16 tile = pbMapWork->map[row][col];

            if ((tile & 0x800) == 0) {
                if (work->flg == 0) {
                    callbackResult = callbacks[work->value]((s16)col, (s16)row, 0);
                }
                {
                    s32 drawCount = pbDrawMapBlock(col, row,
                                                   callbackResult, 0, tag);
                    pbMapWork_t *mapWork = pbMapWork;
                    mapWork->drawCount = mapWork->drawCount + drawCount;
                }
            }

            if ((pbMapWork->map[row][col] >> 13) == 1) {
                if (work->flg == 0) {
                    callbackResult = callbacks[work->value]((s16)col, (s16)row, 2);
                }
                {
                    s32 drawCount = pbDrawMapBlock(col, row,
                                                   callbackResult, 1, tag);
                    pbMapWork_t *mapWork = pbMapWork;
                    mapWork->drawCount = mapWork->drawCount + drawCount;
                }
            }
        }
    }

    ot = &sdfGrOtTable[0x27];
    ot->regFunc(ot, tag);
    return 0;
}


void pb_draw_mapbase_Shutdown(dds3ProcessID_t *id) {
    pbProcHandle_t *panel = id->workdata;
    pbExit_t *work = panel->data.mat;
    sdfMatFreeDelayed(work->mat);
    sdfChipFreeDelayedDirect(work);
    sdfChipFreeDelayedDirect(panel);
}

void pbInitMapBaseMat(pbProcHandle_t *panel) {
    pbExit_t *work = panel->data.mat;
    pbBuildMapBaseVerts(panel);
    work->mat = sdfMatNew();
    sdfMatSetTex(work->mat, pbMapWork->baseTex);
}

void pbBuildMapBaseVerts(pbProcHandle_t *panel) {
    u32 row, col;
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            u32 i = col + row * 6;
            SDF_VU0_COPYVECTOR(&pbMapBaseNormals[i], &pbMapSideNormals[row]);
            SDF_VU0_COPYVECTOR(&pbMapBaseVerts[i], &pbMapCubeVerts[pbMapCubeIndex[i]]);
        }
    }
}

void pbSetPrimMatrix(sdfVector4_t *rot, const sdfVector3_t *pos, void *prim) {
    pbMatrix_t m;
    SetRotateMatrixXYZ(rot);
    StoreMatrix(&m);
    m.v[3].x = pos->x;
    m.v[3].y = pos->y;
    m.v[3].z = pos->z;
    LoadMatrix(&m);
    sdf3DPrimLinkTm(prim, 0);
}

/* Incomplete array bounds keep pbNeighborOffsets on %hi/%lo rather than %gp_rel.
 * Copying the 8-byte offset table as pbNeighborOffsetTable_t gives movstrsi
 * a distinct alias set instead of __builtin_memcpy's alias set 0, allowing
 * sched1 to reorder the copy against pbMapWork->map[y][x] without barriers. */
extern s8 pbNeighborOffsets[][2];
extern const s32 pbNeighborBitIndex[];
typedef struct { s8 xy[4][2]; } pbNeighborOffsetTable_t;

/* Computes the 8-bit valid-slot mask around (x, y) on the 20x20 map grid
 * for placement mode 0, mode 1, or general neighbor-empty checks. */
u8 pbFindBlockSlot(s16 x, s16 y, s32 mode)
{
    pbNeighborOffsetTable_t offsets;
    s32 bits[4];
    u16 cell;
    u32 kind, neighborKind, i;
    s32 nx, ny, outside;
    s16 result;
    u16 neighbor;
    s16 blocked;

    cell = pbMapWork->map[y][x];
    offsets = *(const pbNeighborOffsetTable_t *)pbNeighborOffsets;
    result = 0;
    __builtin_memcpy(bits, pbNeighborBitIndex, sizeof(bits));
    kind = cell >> 13;

    /* Early-exit on center cell constraints for placement modes 0 and 1. */
    if (mode == 0) {
        result = kind == 0;
        if (cell & 0x800) {
            return 0;
        }
    } else if (mode == 1) {
        result = 1;
        if (kind == 0) {
            return 0;
        }
    }

    for (i = 0; i < 4; i++) {
        s32 inY, inX;

        ny = y + offsets.xy[i][1];
        nx = x + offsets.xy[i][0];
        /* Keep negated scalar predicates separate so 15.ce lowers to sltiu + movz. */
        inY = ((u32)ny < 20);
        inX = ((u32)nx < 20);
        outside = !inX;
        if (!inY) {
            outside = 1;
        }

        neighbor = pbMapWork->map[ny][nx];
        blocked = neighbor & 0x800;
        neighborKind = neighbor >> 13;

        if (mode == 0) {
            if (!outside) {
                if (blocked != 0) {
                    result |= 1 << bits[i];
                }
                if (kind == 0 && neighborKind == 1) {
                    result |= 1 << bits[i];
                }
                if (kind >= 2) {
                    result |= 1 << bits[i];
                }
            }
        } else if (mode == 1) {
            if (neighborKind < 2) {
                result |= 1 << bits[i];
            }
        } else if (!outside && neighborKind != 1) {
            result |= 1 << bits[i];
        }
    }
    return result;
}

/*
 * The mode-other arm selects the real updated mask only for an empty cell.
 * Keeping that mask and its kind together at this point preserves the
 * distinct predicate register in the late conditional move. The register
 * choices are local to each actual neighbor decision. The empty compiler
 * constraints do not emit instructions or impose a memory barrier.
 */
#define PB_CARDINAL_SELECT(bit, modeReg)                                      \
    FAKEMATCH_ASM_REG(s32, modeOne, modeReg) = 1;                              \
    s32 nextMask = result | (bit);                                            \
    if (mode == modeOne) {                                                    \
        s32 qualifies = neighborKind < 2;             \
        if (qualifies) {                                                      \
            FAKEMATCH_ASM_LIVE(result);                                       \
            result |= (bit);                                                  \
        }                                                                     \
    } else {                                                                  \
        FAKEMATCH_ASM_LIVE_WITH_INPUT(nextMask, neighborKind);                 \
        if (!neighborKind) {                                                  \
            FAKEMATCH_ASM_REG(s32, selected, "$8") = nextMask;                 \
            result = selected;                                                \
        }                                                                     \
    }

s32 func_001D35F0(s16 x, s16 y, s32 mode)
{
    s32 X = x;
    s32 Y = y;
    s32 result;
    if (!mode) {
        pbMapWork_t *map = pbMapWork;
        u16 cell = map->map[Y][X];
        u32 kind = cell >> 13;
        result = kind == 0;
        if (cell & 0x800) {
            return 0;
        }
    } else {
        pbMapWork_t *map = pbMapWork;
        u16 cell = map->map[Y][X];
        u32 kind = cell >> 13;
        result = 1;
        if (kind == 0) {
            return 0;
        }
    }
    {
        pbMapWork_t *map = pbMapWork;
        u32 neighborKind;
        if (X + 1 >= 20) {
            result |= 8;
        } else {
            u16 cell = map->map[Y][X + 1];
            neighborKind = cell >> 13;
            if (!mode) {
                if (cell & 0x800) {
                    result |= 8;
                }
            } else {
                PB_CARDINAL_SELECT(8, "$12")
            }
        }
        {
            u16 cell;
            if (X - 1 < 0) {
                goto leftBlocked;
            }
            cell = map->map[Y][X - 1];
            neighborKind = cell >> 13;
            if (!mode) {
                if (!(cell & 0x800)) {
                    goto leftDone;
                }
leftBlocked:
                FAKEMATCH_ASM_LIVE(result);
                result |= 16;
                goto leftDone;
            } else {
                PB_CARDINAL_SELECT(16, "$12")
            }
leftDone:
            ;
        }
        if (Y + 1 >= 20) {
            result |= 2;
        } else {
            u16 cell = map->map[Y + 1][X];
            neighborKind = cell >> 13;
            if (!mode) {
                if (cell & 0x800) {
                    result |= 2;
                }
            } else {
                PB_CARDINAL_SELECT(2, "$12")
            }
        }
        if (Y - 1 < 0) {
            result |= 4;
        } else {
            u16 cell = map->map[Y - 1][X];
            neighborKind = cell >> 13;
            if (!mode) {
                if (cell & 0x800) {
                    result |= 4;
                }
            } else {
                PB_CARDINAL_SELECT(4, "$5")
            }
        }
    }
    return result;
}

#undef PB_CARDINAL_SELECT

extern sdfVector2_t pbMapUvSpecial0[];
extern u32 *sdf3DPrimMakePoly(sdf3DPrimPolyParm_t *request);
extern void sdfDrawTagLink(sdfDrawTag_t *tag, addr_t packet);

void pbDrawMapPoly(sdfVector4_t *base, sdfDrawTag_t *tag)
{
    sdfVector4_t vertices[6];
    sdf3DPrimPolyParm_t request;
    f32 x = base->x;
    f32 y = base->y;
    f32 z = base->z;
    f32 w = base->w;
    sdfVector4_t *out;
    u32 i;

    for (i = 0, out = vertices; i < 6; i++) {
        out->x = pbMapCubeVerts[pbMapCubeIndex[i]].component[0] + x;
        out->y = pbMapCubeVerts[pbMapCubeIndex[i]].component[1] + y;
        out->z = pbMapCubeVerts[pbMapCubeIndex[i]].component[2] + z;
        out->w = pbMapCubeVerts[pbMapCubeIndex[i]].component[3] + w;
        out++;
    }
    memset(&request, 0, sizeof(request));
    request.color = 0x80808080;
    request.faceCount = 2;
    request.pointCount = 6;
    request.normal = pbMapBaseNormals;
    request.uv = pbMapUvSpecial0;
    request.vertex = vertices;
    sdfDrawTagLink(tag, EE_ADDR(sdf3DPrimMakePoly(&request)));
}

extern void pbDrawMapPoly(sdfVector4_t *base, sdfDrawTag_t *tag);

void pb_1D3940(s32 x, s32 y, sdfDrawTag_t *tag)
{
    sdfVector4_t rotation __attribute__((aligned(16)));
    pbPosition4_t position __attribute__((aligned(16)));
    sdfVector4_t geometry __attribute__((aligned(16)));

    memset(&rotation, 0, 0x10);
    memset(&position, 0, 0x10);
    memset(&geometry, 0, 0x10);
    geometry.y = 20.0f;
    position.xyz.x = x * 40 - 380;
    position.xyz.z = y * 40 - 380;
    pbSetPrimMatrix(&rotation, &position.xyz, tag);
    pbDrawMapPoly(&geometry, tag);
}


/* NON_MATCHING. Behaviour checked against retail: 3 PCSX2 call vectors give the same return and memory,
 * seq38, covering only the paths those calls took.
 * (sdfport 73e010f, tools/funcvec, tests/funcvec.sh). */
const s32 pbNeighborBitIndex[6] = { 3, 4, 1, 2, 0, 0 };

#ifdef NON_MATCHING
extern sdfVector2_t pbMapUvSpecial23[], pbMapUvSpecial5[], pbMapUvSpecial4[], pbMapUvSpecial1[];
extern u32 pbMapSpecialColorTable[];
extern const f64 pbMapOffsetXNeg, pbMapOffsetXPos, pbMapOffsetZNeg, pbMapOffsetZPos;

s32 pbDrawMapPolyTransformed(sdfVector4_t *base, u8 drawFlags, s32 special, sdfDrawTag_t *tag)
{
    sdfVector4_t vertices[36] __attribute__((aligned(16)));
    sdfVector4_t normals[36] __attribute__((aligned(16)));
    sdf3DPrimPolyParm_t request;
    pbMapVertex_t *source;
    sdfVector4_t *vertex;
    f32 x, y, z, w, sourceX, sourceY, sourceZ, sourceW;
    u32 side, corner, count = 0, index, color;

    if (drawFlags == 0) {
        return 0;
    }
    memset(&request, 0, sizeof(request));
    color = pbMapSpecialColorTable[special];
    request.attr = 0x4000;
    request.color = color;
    request.vertex = vertices;
    request.normal = normals;
    switch (special) {
    case 0:
        request.uv = pbMapUvSpecial0;
        break;
    case 1:
        request.uv = pbMapUvSpecial1;
        break;
    case 2:
    case 3:
        request.uv = pbMapUvSpecial23;
        break;
    case 4:
        request.uv = pbMapUvSpecial4;
        break;
    case 5:
        request.uv = pbMapUvSpecial5;
        break;
    }
    for (side = 0; side < 5; side++) {
        if ((drawFlags >> side) & 1) {
            x = base->x;
            y = base->y;
            z = base->z;
            w = base->w;
            for (corner = 0; corner < 6; corner++) {
                index = pbMapCubeIndex[side * 6 + corner];
                source = &pbMapCubeVerts[index];
                vertex = &vertices[count + corner];
                sourceW = source->component[3];
                sourceX = source->component[0];
                sourceY = source->component[1];
                sourceZ = source->component[2];
                vertex->x = sourceX + x;
                vertex->y = sourceY + y;
                vertex->z = sourceZ + z;
                vertex->w = sourceW + w;
                if (special == 6) {
                    vertex->x = (f32)((f64)vertex->x * 0.5);
                    vertex->y = (f32)((f64)vertex->y * 0.5);
                    vertex->z = (f32)((f64)vertex->z * 0.5);
                } else if (special == 1) {
                    if (index >= 4) {
                        vertex->y = vertex->y - 20.0f;
                    }
                    if (drawFlags & 8) {
                        vertex->x = (f32)((f64)vertex->x - pbMapOffsetXNeg);
                    }
                    if (drawFlags & 0x10) {
                        vertex->x = (f32)((f64)vertex->x + pbMapOffsetXPos);
                    }
                    if (drawFlags & 2) {
                        vertex->z = (f32)((f64)vertex->z - pbMapOffsetZNeg);
                    }
                    if (drawFlags & 4) {
                        vertex->z = (f32)((f64)vertex->z + pbMapOffsetZPos);
                    }
                }
                SDF_VU0_COPYVECTOR(&normals[count + corner], &pbMapSideNormals[side]);
            }
            request.faceCount += 2;
            count += 6;
            request.pointCount += 6;
        }
    }
    sdfDrawTagLink(tag, EE_ADDR(sdf3DPrimMakePoly(&request)));
    return request.pointCount;
}
#else
INCLUDE_ASM(const s32, "pb/pbModel", pbDrawMapPolyTransformed);
#endif

extern s32 pbDrawMapPolyTransformed(sdfVector4_t *base, u8 drawFlags,
                                    s32 special, sdfDrawTag_t *tag);

s32 pbDrawMapBlock(s32 x, s32 y, s32 flags, s32 special,
                   sdfDrawTag_t *tag)
{
    /* Retail accepts the full callback result and narrows it at entry. */
    u8 drawFlags = flags;
    sdfVector4_t rotation __attribute__((aligned(16)));
    pbPosition4_t position __attribute__((aligned(16)));
    sdfVector4_t geometry __attribute__((aligned(16)));
    s32 px;
    s32 pz;
    s32 result;

    memset(&rotation, 0, 0x10);
    memset(&position, 0, 0x10);
    memset(&geometry, 0, 0x10);
    result = 0;
    if (drawFlags != 0) {
        px = x * 40 - 380;
        pz = y * 40 - 380;
        position.xyz.x = px;
        position.xyz.z = pz;
        if (special == 0) {
            position.xyz.y = 20.0f;
        } else {
            position.xyz.y = -20.0f;
        }
        pbSetPrimMatrix(&rotation, &position.xyz, tag);
        result = pbDrawMapPolyTransformed(&geometry, drawFlags, special, tag);
    }
    return result;
}

const f64 pbMapOffsetXNeg __attribute__((section(".rodata"))) = 0.19999999999999998335;

const f64 pbMapOffsetXPos __attribute__((section(".rodata"))) = 0.19999999999999998335;

const f64 pbMapOffsetZNeg __attribute__((section(".rodata"))) = 0.19999999999999998335;

const f64 pbMapOffsetZPos __attribute__((section(".rodata"))) = 0.19999999999999998335;


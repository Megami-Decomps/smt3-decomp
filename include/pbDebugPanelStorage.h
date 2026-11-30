#ifndef PB_DEBUG_PANEL_STORAGE_H
#define PB_DEBUG_PANEL_STORAGE_H

#include "common.h"

typedef struct
{
    u8 unk00[8];
    f32 degrees;
    u8 unk0C[4];
} pbFovWork_t;

typedef struct
{
    s16 editing, selection;
    u32 blink;
} pbPanelEditor_t;

extern pbFovWork_t pbDebugFovWork;
/* These 8-byte records live in ordinary BSS, outside the EE GP range. */
extern pbPanelEditor_t pbDebugPanel2Pos __attribute__((section(".bss")));
extern pbPanelEditor_t pbDebugPanel3X __attribute__((section(".bss")));

SIZE_CHECK(pbFovWorkSize, pbFovWork_t, 0x10);
SIZE_CHECK(pbPanelEditorSize, pbPanelEditor_t, 0x8);

#endif

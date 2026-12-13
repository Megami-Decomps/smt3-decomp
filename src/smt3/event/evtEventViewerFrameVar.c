#include "common.h"
#include "kernel.h"
#include "basic.h"
#include "event.h"

/* evtAddFrameInfo allocates a 0x20-byte key; only the list and the frame
 * number are needed here. */


/* Shared track prefix recovered by evtEventViewer. */






extern evtViewerInfo_t *viewerinfo;

extern const char evtFrameVarName[];

extern char evtFrameNumFmt[];

extern sdfGrOt_t sdfGrOtTable[];
SYMBOL_AT(sdfGrOt_t, sdfDebugGrOt, sdfGrOtTable, 0xA60);

extern void *dds3FontReqAllocDrawTag(void);

extern void dds3ConsPanelTagLink(void *aTag, s32 aX, s32 aY, s32 aSx, s32 aSy);

extern s32 sdfDevPrintf(s32 aX, s32 aY, u32 aZ, s32 aAttr, const char *aStr, ...);

extern void sdfDrawTagLink(void *aTag, addr_t aPacket);

extern void sdfPrimLinkRect(void *aTag, s32 aColor, s32 aPrim, s32 aX0, s32 aY0, s32 aX1,
                            s32 aY1, s32 aZ, s32 (*aAllocator)(s32));

extern dds3ProcessID_t *dds3StartProcess(char *v1, u32 dDS3_PRIORITY_DRAW_PB, s32 v2,
                                         s32 v3, dds3ProcessFunc_t drawExit,
                                         dds3ProcessFunc_t deleteExit, void *p);

s32 FrameVarProcess(dds3ProcessID_t *id);

s32 FrameVarProcess(dds3ProcessID_t *id)
{
    void *tag;
    void *cursorTag;
    void *drawTag;
    evtFrameInfo_t *frame;
    s32 color;
    s32 i;
    s32 span;
    s32 x;
    /* These live drawing bounds use callee-saved registers across the real
     * drawing calls. Local bindings retain the native invariant allocation;
     * they are a target-specific reconstruction aid, not original spelling. */
    FAKEMATCH_ASM_REG(s32, origin, "s4");
    FAKEMATCH_ASM_REG(s32, top, "s6");
    FAKEMATCH_ASM_REG(s32, bottom, "s5");

    if (viewerinfo->framedisp == 0 && viewerinfo->menusw == 0) {
        return 0;
    }
    origin = 0x74E0;
    tag = dds3FontReqAllocDrawTag();
    dds3ConsPanelTagLink(tag, 0x1E, 0x190, 0x26, 2);
    sdfDrawTagLink(tag, EE_ADDR(sdfDevPrintf(0x71E0, 0x8580, 0xFEFFFF, 0, evtFrameNumFmt,
                                          viewerinfo->firstframe)));
    sdfPrimLinkRect(tag, 0x80009000, 0, 0x74E0, 0x85A0, 0x8B60, 0x85B8, 0xFEFFFF, NULL);
    /* Signed division consumes a wrapped 32-bit dividend; GS X wraps separately. */
    if (viewerinfo->firstframe > 0) {
        span = (s32)((u32)viewerinfo->firstframe * 360u) / viewerinfo->totalframe;
        sdfPrimLinkRect(tag, 0x80909090, 0, 0x74E0, 0x85A0,
                        (s32)((u32)span * 16u + (u32)origin),
                        0x85B8, 0xFEFFFF, NULL);
    }
    if (viewerinfo->lastframe < (s32)((u32)viewerinfo->totalframe - 1u)) {
        span = (s32)((u32)viewerinfo->lastframe * 360u) / viewerinfo->totalframe;
        sdfPrimLinkRect(tag, 0x80909090, 0,
                        (s32)((u32)span * 16u + (u32)origin),
                        0x85A0, 0x8B60, 0x85B8, 0xFEFFFF, NULL);
    }
    cursorTag = NULL;
    color = (viewerinfo->flags & 1) ? 0x80FFFF00 : 0x8000FFFF;
    span = (s32)((u32)viewerinfo->nowframe * 360u) / viewerinfo->totalframe;
    x = (s32)((u32)span * 16u + (u32)origin);
    sdfPrimLinkRect(tag, color, 0, x, 0x8588,
                    (s32)((((u32)span + 2u) << 4) + (u32)origin), 0x85D8, 0xFEFFFF, NULL);
    sdfDrawTagLink(tag, EE_ADDR(sdfDevPrintf(x, 0x85E0, 0xFEFFFF,
                                          (viewerinfo->flags & 1) ? 5 : 6, evtFrameNumFmt,
                                          viewerinfo->nowframe)));
    sdfDrawTagLink(tag, EE_ADDR(sdfDevPrintf(0x8B60, 0x8580, 0xFEFFFF, 0, evtFrameNumFmt,
                                          viewerinfo->lastframe)));
    if (viewerinfo->framelist_target != NULL && viewerinfo->menusw == 1) {
        frame = viewerinfo->framelist_target->children;
        i = 0;
        if (frame != NULL) {
            top = 0x85A0;
            bottom = 0x85F8;
            do {
                if (i == viewerinfo->frameCursor + viewerinfo->frameFirst) {
                    cursorTag = dds3FontReqAllocDrawTag();
                    color = 0x800000FF;
                    drawTag = cursorTag;
                } else {
                    drawTag = tag;
                    color = 0x8000FFFF;
                }
                span = frame->frame * 360 / viewerinfo->totalframe;
                i++;
                sdfPrimLinkRect(drawTag, color, 0, (s32)((u32)origin + (u32)span * 16u), top,
                                (s32)((u32)origin + (((u32)span + 2u) << 4)), bottom, 0xFEFFFF, NULL);
                frame = frame->next;
            } while (frame != NULL);
        }
    }

    sdfDebugGrOt.regFunc(&sdfDebugGrOt, tag);
    if (cursorTag != NULL) {
        sdfDebugGrOt.regFunc(&sdfDebugGrOt, cursorTag);
    }
    return 0;
}


dds3ProcessID_t *evtInitFrameVar(void)
{
    return dds3StartProcess(evtFrameVarName, 0x2AF9, 1, 1, FrameVarProcess, NULL, NULL);
}

const char evtFrameVarName[24] = "FrameVar";

const char evtFrameHeadSoftenBias[16] = "SOFTEN_BIAS";


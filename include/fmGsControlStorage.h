#ifndef FM_GS_CONTROL_STORAGE_H
#define FM_GS_CONTROL_STORAGE_H

#include "font.h"

typedef struct FontGsControl_t FontGsControl_t;

struct FontGsControl_t {
    sdfMemHandle_t *mh;
    sdfMemHandle_t *ud_mh;
    s32 unit_width; /* 0x08 */
    s32 unit_height; /* 0x0C */
    s32 unit_size; /* 0x10 */
    s32 unit_num_max; /* 0x14 */
    u32 unit_nums; /* 0x18 */
    FontMem_t *root; /* 0x1C */
};

extern FontGsControl_t gFGC;

SIZE_CHECK(FontGsControlBytes, FontGsControl_t, 0x20);

#endif

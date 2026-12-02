#ifndef ITF_PANEL_DRAW_COLOR_H
#define ITF_PANEL_DRAW_COLOR_H

#include "common.h"

enum { ITF_DRAW_COLOR_ALPHA = 3 };

/* The scaler writes the same four words shared by indexed draw packets. */
typedef struct {
    u32 components[4];
} itfDrawColor_t;

#endif

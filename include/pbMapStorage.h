#ifndef PB_MAP_STORAGE_H
#define PB_MAP_STORAGE_H

#include "kernel.h"

typedef struct {
    dds3ProcessID_t *id;
} pbMapEditorState_t;

/* Consumers need only the process-link prefix and reference its full address. */
extern pbMapEditorState_t pbMapEditorState[];
extern char pbMapPathBuf[];

#endif

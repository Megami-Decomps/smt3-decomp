#include "pbMapStorage.h"

pbMapEditorState_t pbMapEditorState[1] __attribute__((section(".bss")));

SIZE_CHECK(PbMapEditorStateSize, pbMapEditorState_t, 0x4);

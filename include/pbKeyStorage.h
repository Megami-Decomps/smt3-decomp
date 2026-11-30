#ifndef PB_KEY_STORAGE_H
#define PB_KEY_STORAGE_H

#include "common.h"

/* Each camera rotation has four directions and one unchanged action. */
enum { PB_KEY_MODE_COUNT = 4, PB_KEY_ACTION_COUNT = 5 };
extern u8 keyAct[];

#endif

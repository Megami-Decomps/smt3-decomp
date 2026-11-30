#include "common.h"

char effBTLPlayerSphereLabel[0x20] __attribute__((section(".bss"), aligned(16)));
char effBTLEnemySphereLabel[0x20] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(effBTLPlayerSphereLabelBytes, effBTLPlayerSphereLabel, 0x20);
SIZE_CHECK(effBTLEnemySphereLabelBytes, effBTLEnemySphereLabel, 0x20);

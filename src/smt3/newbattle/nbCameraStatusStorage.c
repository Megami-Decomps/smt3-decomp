#include "sdf_types.h"

sdfVector4_t nbCameraEnemyBadFlag __attribute__((section(".bss"), aligned(16)));
sdfVector4_t nbCameraEnemyBadSaved __attribute__((section(".bss"), aligned(16)));
sdfVector4_t nbCameraNegoBougaiVec __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(nbCameraEnemyBadFlagBytes, nbCameraEnemyBadFlag, 0x10);
SIZE_CHECK(nbCameraEnemyBadSavedBytes, nbCameraEnemyBadSaved, 0x10);
SIZE_CHECK(nbCameraNegoBougaiVecBytes, nbCameraNegoBougaiVec, 0x10);

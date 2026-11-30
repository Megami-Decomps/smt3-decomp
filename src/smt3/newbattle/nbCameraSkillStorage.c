#include "nbCameraSkillStorage.h"

u128 nbCameraAnalyzeVec __attribute__((section(".bss"), aligned(16)));
nbCameraSkillInfo_t nbCameraSkillNBSInfo __attribute__((section(".bss")));
u128 nbCameraCut1EnemyVec __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(nbCameraAnalyzeVecBytes, nbCameraAnalyzeVec, 0x10);
SIZE_CHECK(nbCameraSkillNBSInfoBytes, nbCameraSkillNBSInfo, 0x30);
SIZE_CHECK(nbCameraCut1EnemyVecBytes, nbCameraCut1EnemyVec, 0x10);

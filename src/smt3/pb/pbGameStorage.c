#include "sdf_types.h"

struct pbProcHandle_t;

/* The game initializes four character handles; camera mode saves both full
 * view vectors here with aligned quadword copies. */
struct pbProcHandle_t *mychar[4] __attribute__((section(".bss")));
sdfVector4_t pbSavedViewCamera[2] __attribute__((section(".bss"), aligned(16)));

SIZE_CHECK(PbCharacterHandleStorageSize, struct pbProcHandle_t *[4], 0x10);
SIZE_CHECK(PbSavedViewCameraStorageSize, sdfVector4_t[2], 0x20);

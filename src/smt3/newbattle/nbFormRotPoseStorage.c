#include "nbFormationVectors.h"

/* nbSetFormRot publishes one aligned VU0 vector before handing it to the model. */
nbFormationVector_t nbFormRotPose __attribute__((section(".bss")));

SIZE_CHECK(nbFormRotPoseBytes, nbFormRotPose, 0x10);

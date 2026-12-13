#include "sf3/recovered.h"

/* Ported from the SF2 repository source (collision_init.c). */
int32_t iCollisionGobj2Faces(uint8_t *gobj);

int32_t iCollisionGobjUpdateModeDetectorMotion(uint8_t *gobj)
{
    iCollisionGobj2Faces(gobj);
    return 1;
}

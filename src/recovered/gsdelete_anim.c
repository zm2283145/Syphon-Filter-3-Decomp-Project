#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/game_object_activate.c, SF2 retail 0x800A37BC); names from the SF2 SYPHON.MAP. */

void GSDeleteAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayDeleteAnim(void *camera, SfAddress anim);
    EGSDisplayDeleteAnim(gCameraArray, anim);
}

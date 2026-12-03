#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/game_object_activate.c, SF2 retail 0x800A3790); names from the SF2 SYPHON.MAP. */

void GSAddAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayAddAnim(void *camera, SfAddress anim);
    EGSDisplayAddAnim(gCameraArray, anim);
}

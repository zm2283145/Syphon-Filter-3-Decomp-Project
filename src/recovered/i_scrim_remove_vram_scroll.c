#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_scrim_remove_vramscroll.c; names from the SF2 SYPHON.MAP. */

void iScrimRemoveVRAMScroll(SfAddress *camera)
{
    extern uint8_t mPMI[];
    int i;
    SfAddress display = camera[0];
    for (i = 0; i < 13; i++)
        EGSDisplayDeletePoly(display, mPMI + i * 32);
}

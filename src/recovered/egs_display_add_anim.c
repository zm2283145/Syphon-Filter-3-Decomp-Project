#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_add_anim.c; names from the SF2 SYPHON.MAP. */

int EGSDisplayAddAnim(char *camera, SfAddress *anim)
{
    unsigned int flags;
    if (*(int *)(camera + 0x14))
        return 0;
    if (anim == 0)
        return 1;
    if (anim[0])
        return 0;
    flags = *(unsigned int *)(anim[4] + 0x28);
    if (flags & 0x800000)
        return 0;
    if ((flags & 0x2400000) == 0x400000)
        ((uint8_t *)anim)[8] |= 0x10;
    anim[0] = EGSListAdd((SfAddress *)(camera + 0x8c), (uint32_t)anim);
    return 0;
}

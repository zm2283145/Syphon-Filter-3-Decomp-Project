#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcdo_no_damage.c; names from the SF2 SYPHON.MAP. */

int NPCDoNoDamage(int index)
{
    SfAddress gobj = gGobjArray[index];
    int flags = *(int *)(*(SfAddress *)(gobj + 0x1c) + 4) & 0x10;
    return flags ? 1 : 0;
}

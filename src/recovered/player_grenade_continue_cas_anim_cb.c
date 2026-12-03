#include "sf3/recovered.h"

/* Adapted from SF2 src/recovered/sf2_player_grenade_continue_cas_anim_cb.c:
 * SF3 player records are 0x594 bytes; gGobjArrayFar aliases gGobjArray with
 * an incomplete type (absolute addressing). Names from the SF2 SYPHON.MAP. */
extern SfAddress *gGobjArrayFar[];

void PlayerGrenadeContinueCASAnimCB(short id)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    char *gobj = (char *)gGobjArrayFar[0][id];
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        *(unsigned int *)(*(char **)(gobj + 0x20) + 0x34) |= 0x10;
}
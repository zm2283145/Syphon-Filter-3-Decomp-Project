#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_parachute_increase_player_collision_radius_while_attached.c; names from the SF2 SYPHON.MAP. */

void iParachuteIncreasePlayerCollisionRadiusWhileAttached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e) * 2, *(short *)(gLevData + 0x50) * 2);
    ((void (*)(int))EGSDisplaySetCollideY)((short)(gLevDataCollideY * 2));
}

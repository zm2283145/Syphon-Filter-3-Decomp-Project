#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_parachute_revert_player_collision_radius_after_detached.c; names from the SF2 SYPHON.MAP. */

void iParachuteRevertPlayerCollisionRadiusAfterDetached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e), *(short *)(gLevData + 0x50));
    ((void (*)(int))EGSDisplaySetCollideY)(gLevDataCollideY);
}

/* SF3 retail BIN/MENU.OVL +0x3848: PlayerClearNoFallFlag. Ported from the SF2 recovered
 * src/recovered/player_no_fall_clear.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void PlayerClearNoFallFlag(void)
{
    sf3_player_no_fall_flag = 0;
}

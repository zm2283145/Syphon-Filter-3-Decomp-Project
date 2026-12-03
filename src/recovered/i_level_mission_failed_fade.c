#include "sf3/recovered.h"
/* Adapted from SF2 src/recovered/sf2_i_level_mission_failed_fade.c (SF3 field offset 0xf4); names from the SF2 SYPHON.MAP. */

void iLevelMissionFailedFade(int arg)
{
    extern char *gPlayerInfo;
    extern void iLevelGameOverFade(int);
    *(*(char **)(*(char **)(gPlayerInfo + 0x20) + 0xf4) + 0x15) = 1;
    iLevelGameOverFade(arg);
}

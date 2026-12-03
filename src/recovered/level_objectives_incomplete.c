#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_level_objectives_incomplete.c; names from the SF2 SYPHON.MAP. */

void LevelObjectivesIncomplete(void)
{
    extern unsigned char gMissionFailed;
    extern int gStringTable[];
    extern void StringMissionFailedMsg(void);
    extern void LevelMissionStatusMsg(int);
    if (gMissionFailed)
        StringMissionFailedMsg();
    else
        LevelMissionStatusMsg(gStringTable[4]);
}

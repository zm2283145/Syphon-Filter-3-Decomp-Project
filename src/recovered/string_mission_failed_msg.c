#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/string_messages.c, SF2 retail 0x800A9CEC); names from the SF2 SYPHON.MAP. */

void StringMissionFailedMsg(void)
{
    extern SfAddress gStringTable[];
    extern void LevelMissionStatusMsg(SfAddress string);
    LevelMissionStatusMsg(gStringTable[8]);
}

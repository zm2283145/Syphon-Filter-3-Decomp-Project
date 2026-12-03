#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/save_player_virginal.c, SF2 retail 0x800AE288); names from the SF2 SYPHON.MAP. */

uint32_t SaveGetHighestLevel(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mLevelData[];
    if (gSysInfo < 0x13 && gSysInfo >= mLevelData[1]) {
        mLevelData[1] = gSysInfo;
    }
    return mLevelData[1];
}

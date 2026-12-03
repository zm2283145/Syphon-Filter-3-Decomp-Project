#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/save_player_virginal.c, SF2 retail 0x800AE2D4); names from the SF2 SYPHON.MAP. */

int32_t SaveIsPlayerVirginal(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mSolData[];
    return *(uint16_t *)(mSolData + gSysInfo * 0xB0) == 0;
}

#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B29B0); names from the SF2 SYPHON.MAP. */

void ssOnScreenTimerStop(void)
{
    extern uint8_t gPlayerInfo[];
    extern void InterfaceCountdownAbort(SfAddress countdown);
    InterfaceCountdownAbort(*(SfAddress *)(gPlayerInfo + 0xF0));
}

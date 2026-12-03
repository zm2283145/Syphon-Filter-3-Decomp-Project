#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B02F8); names from the SF2 SYPHON.MAP. */

void ssCheatEnable(uint32_t cheat)
{
    extern uint32_t gCheatInfo;
    gCheatInfo |= 1 << cheat;
}

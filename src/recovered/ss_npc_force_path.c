#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1588); names from the SF2 SYPHON.MAP. */

void ssNpcForcePath(uint32_t npc, uint32_t path)
{
    ((void (*)(SfAddress, uint32_t))npcForcePath)(gGobjArray[(int16_t)npc], path);
}

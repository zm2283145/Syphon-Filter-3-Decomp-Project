#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1E64); names from the SF2 SYPHON.MAP. */

void ssHumanSetDirection(uint32_t npc, uint32_t direction)
{
    extern void ObjectOrientHuman(SfAddress gobj, uint32_t direction);
    ObjectOrientHuman(gGobjArray[(int16_t)npc], direction);
}

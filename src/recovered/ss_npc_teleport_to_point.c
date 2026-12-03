#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1644); names from the SF2 SYPHON.MAP. */

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c); names from the SF2 SYPHON.MAP. */
void ssNpcTeleportToPoint(uint32_t npc, uint32_t point)
{
    extern void npcTeleportToPoint(SfAddress gobj, uint32_t point);
    npcTeleportToPoint(gGobjArray[(int16_t)npc], point);
}
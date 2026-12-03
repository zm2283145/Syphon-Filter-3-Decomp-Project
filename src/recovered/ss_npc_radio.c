#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B167C); names from the SF2 SYPHON.MAP. */

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c); names from the SF2 SYPHON.MAP. */
void ssNpcRadio(uint32_t npc, uint32_t message)
{
    extern void NPCRadio(SfAddress gobj, uint32_t message);
    NPCRadio(gGobjArray[(int16_t)npc], message);
}
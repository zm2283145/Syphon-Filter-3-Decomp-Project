#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1478); names from the SF2 SYPHON.MAP. */

void ssNpcFollowGabe(uint32_t npc, uint32_t distance)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    if (distance) {
        **(uint32_t **)(object + 0x1C) |= 0x20800000;
        **(uint32_t **)(object + 0x1C) &= 0xE7FCFFFF;
        npcCrouchRelease(object);
        (*(uint8_t **)(object + 0x1C))[0x15] = distance;
        return;
    }
    **(uint32_t **)(object + 0x1C) |= 0x20800000;
    **(uint32_t **)(object + 0x1C) &= 0xE7FCFFFF;
    npcCrouchRelease(object);
    (*(uint8_t **)(object + 0x1C))[0x15] = 0xFF;
}

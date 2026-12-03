#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B15C0); names from the SF2 SYPHON.MAP. */

void ssNpcDestinationPoint(uint32_t npc, uint32_t point)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data;
    **(uint32_t **)(object + 0x1C) |= 0x10800000;
    **(uint32_t **)(object + 0x1C) &= 0xD7FCFFFF;
    data = *(uint8_t **)(object + 0x1C);
    if (*(uint32_t *)data & 0x100) {
        *(uint32_t *)(data + 4) |= 0x2000;
    }
    (*(uint8_t **)(object + 0x1C))[0x15] = point;
}

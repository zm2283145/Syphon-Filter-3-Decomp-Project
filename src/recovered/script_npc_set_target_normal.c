#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1100); names from the SF2 SYPHON.MAP. */

void ssNpcSetTargetNormal(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data = *(uint8_t **)(object + 0x1C);
    int16_t *target;
    if (*(uint32_t *)data & 0x80) {
        *(uint32_t *)(*(uint8_t **)(data + 8) + 0x24) &= 0xFFE0FFFF;
        target = *(int16_t **)(object + 0x14);
        if (*target == *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10)) {
            *target = -1;
        }
    }
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = -1;
    **(uint32_t **)(object + 0x1C) &= ~0x40000;
}

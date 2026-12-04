#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B13B4); names from the SF2 SYPHON.MAP. */

void ssNpcCrouch(uint32_t npc, uint32_t crouch)
{
    extern void CASRequestAction(int32_t index, uint32_t action);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data;
    if (crouch) {
        data = *(uint8_t **)(object + 0x1C);
        if (*(uint32_t *)data & 0x80) {
            if (!(*(uint32_t *)(data + 4) & 0x100)) {
                CASRequestAction(*(int16_t *)(object + 2), 11);
            }
        } else {
            *(uint32_t *)(data + 4) |= 0x100;
        }
        *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) &= ~0x200;
        (*(uint8_t **)(object + 0x1C))[0x16] = 0xFF;
        return;
    }
    npcCrouchRelease(object);
}

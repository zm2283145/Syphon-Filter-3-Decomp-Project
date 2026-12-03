#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1888); names from the SF2 SYPHON.MAP. */

void ssNpcFakeMakeCop(uint32_t npc, uint32_t cop)
{
    extern uint8_t *gameObjectsInfo;
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    int16_t *target;
    if (cop) {
        *(uint32_t *)(*(int16_t *)(object + 2) * 0x4C + gameObjectsInfo + 0x28) |= 0x100;
    } else {
        *(uint32_t *)(*(int16_t *)(object + 2) * 0x4C + gameObjectsInfo + 0x28) &= ~0x100;
    }
    target = *(int16_t **)(object + 0x14);
    if (target) {
        *target = -1;
    }
}

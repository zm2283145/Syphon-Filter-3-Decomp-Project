#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetTarget (masked-relocation match). Field meanings are authored. */
void NPCChangingTarget(int32_t id, uint32_t target, int32_t current);

void ssNpcSetTarget(uint32_t npc, uint32_t target)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    if (**(uint32_t **)(object + 0x1C) & 0x80) {
        NPCChangingTarget(*(int16_t *)(object + 2), target, **(int16_t **)(object + 0x14));
        (*(uint8_t **)(*(uint8_t **)(object + 0x1C) + 8))[0x38] = 0;
    }
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = target;
}
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetFireMode (masked-relocation match). Field meanings are authored. */
void ssNpcSetFireMode(uint32_t npc, uint32_t mode)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *aim;
    *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 0xC) = (*(uint32_t *)(*(uint8_t **)(object + 0x1C) + 0xC) & ~0xF) | (mode & 0xF);
    if (mode) {
        *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) |= 0x40;
        if (**(uint32_t **)(object + 0x1C) & 0x80) {
            aim = *(uint8_t **)(*(uint8_t **)(object + 0x1C) + 8);
            if ((*(uint32_t *)(aim + 0x24) & 0x1F0000) == 0) {
                aim[0x38] = 0;
            }
        }
    }
}
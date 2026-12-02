#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round93.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void BEAMObjInit(uint8_t *object)
{
    extern void Sf3InitLookupObjectRole(int16_t id, int32_t option);
    extern SfAddress Sf3InitObjectTableRole;
    SfAddress outer;
    SfAddress inner;
    int16_t id;
    object[0x26] = 0;
    Sf3InitLookupObjectRole(*(int16_t *)(object + 2), 0);
    outer = *(SfAddress *)(object + 8);
    inner = *(SfAddress *)(uintptr_t)(outer + 0x10);
    *(uint32_t *)(uintptr_t)(inner + 0x28) |= 0x100000;
    object[0] &= 0xBD;
    id = *(int16_t *)(object + 2);
    *(int16_t *)(uintptr_t)(Sf3InitObjectTableRole + id * 76 + 0x48) = -1;
    *(SfAddress *)(object + 4) = 0;
}

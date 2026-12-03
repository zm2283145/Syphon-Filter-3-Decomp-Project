#include "sf3/recovered.h"

extern void sf3_fog_arena1_native_call_160E8(void *first, void *second);

void SF3FOG_Arena1SetupObject_518(uint8_t *object)
{
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 6) = 600;
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = 150;
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 14) = 0;
    **(uint32_t **)(object + 0x14) |= 0x10000;
    sf3_fog_arena1_native_call_160E8(**(void ***)(*(uint8_t **)(object + 0x20) + 0xF8),
                                     *(void **)(object + 8));
}

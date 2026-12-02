#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init.c
 * (2026 Timur Gagiev); see the project LICENSE. SF3 uses later fields. */
void SniperGobjInit(uint8_t *object)
{
    *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x274) = 0x33B;
    *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x278) = 0x33B;
}

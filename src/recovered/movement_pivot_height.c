#include "sf3/recovered.h"

uint32_t MovementGobjGetPivotPointHeightAboveLowestPoint(const uint8_t *object)
{
    const uint8_t *movement =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    int32_t pivot = *(const int16_t *)(movement + 0x10a);
    uint32_t lowest = *(const uint32_t *)(movement + 4);
    pivot -= 6;
    return lowest - (uint32_t)pivot;
}

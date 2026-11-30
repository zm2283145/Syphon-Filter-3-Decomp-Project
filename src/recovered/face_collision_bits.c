#include "sf3/recovered.h"

void iFaceCollisionClearOutTempProximityBits(uint8_t *face)
{
    if (face == NULL)
        return;
    do {
        uint32_t mask = 0xfffffff1u;
        uint16_t *flags = (uint16_t *)(face + 0x1a);
        *flags = (uint16_t)(*flags & mask);
        face = (uint8_t *)(uintptr_t)*(SfAddress *)(face + 4);
    } while (face != NULL);
}

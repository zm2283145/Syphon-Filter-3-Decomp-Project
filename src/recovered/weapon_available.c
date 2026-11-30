#include "sf3/recovered.h"

uint32_t WeaponNumAvailable(const uint8_t *owner)
{
    const uint32_t *weapons = (const uint32_t *)(uintptr_t)
                              *(const uint32_t *)(owner + 32);
    const uint32_t *masks = weapons + 15;
    uint32_t count = 0;
    uint32_t bits = masks[0];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    bits = masks[1];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    return count;
}

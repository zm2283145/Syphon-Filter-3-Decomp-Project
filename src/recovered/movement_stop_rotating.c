#include "sf3/recovered.h"

int32_t movementGobjIsStopMovingAndRotating(uint8_t *object)
{
    uint8_t *movement = *(uint8_t **)(object + 0x0c);
    uint32_t flags = *(uint32_t *)(movement + 0x104);

    if ((flags & 0x400) != 0 &&
        (*(uint32_t *)(movement + 0x154) & 0x40000) != 0) {
        /* Keep checking the movement and rotation axes. */
    } else if ((flags & 0x200) != 0)
        return 0;

    if ((uint32_t)(*(int32_t *)(movement + 0x60) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x64) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x68) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe0) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe4) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe8) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xf0) + 0x1200) <= 0x2400 &&
        (uint32_t)(*(int32_t *)(movement + 0xf4) + 0x1200) <= 0x2400) {
        register uint32_t test __asm__("$2");
        test = (uint32_t)(*(int32_t *)(movement + 0xf8) + 0x1200) <= 0x2400;
        if (test)
            return 1;
    }
    return 0;
}

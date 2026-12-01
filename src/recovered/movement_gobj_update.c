#include "sf3/recovered.h"

void iMovementGobjUpdateMovement(uint8_t *object, uint8_t translate,
                                  uint8_t rotate)
{
    uint8_t *movement =
        (uint8_t *)(uintptr_t)*(SfAddress *)(object + 0x0c);
    if (translate) {
        uint32_t current_x = *(uint32_t *)(movement + 0x50);
        uint32_t x = *(uint32_t *)(movement + 0x60);
        uint32_t y = *(uint32_t *)(movement + 0x64);
        uint32_t z = *(uint32_t *)(movement + 0x68);
        *(uint32_t *)(movement + 0x50) = current_x + x;
        *(uint32_t *)(movement + 0x54) += y;
        *(uint32_t *)(movement + 0x58) += z;
    }
    if (rotate) {
        uint32_t current_x = *(uint32_t *)(movement + 0xd0);
        uint32_t x = *(uint32_t *)(movement + 0xe0);
        uint32_t y = *(uint32_t *)(movement + 0xe4);
        uint32_t z = *(uint32_t *)(movement + 0xe8);
        *(uint32_t *)(movement + 0xd0) = current_x + x;
        *(uint32_t *)(movement + 0xd4) += y;
        *(uint32_t *)(movement + 0xd8) += z;
    }
}

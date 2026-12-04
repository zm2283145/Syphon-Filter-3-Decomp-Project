#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/core_round9.c with the SF3 camera offset (0x14a0->0x14ec); names from the SF2 SYPHON.MAP. */

uint8_t *iGameCameraFindFirstFixedCamWithMatchingCameraMode(const uint8_t *camera,
                                                            uint32_t mode)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)(camera + 0x14ec);
    while (node) {
        uint8_t *fixed = (uint8_t *)(uintptr_t)*(const uint32_t *)node;
        if (*(uint32_t *)fixed == mode)
            return fixed;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}
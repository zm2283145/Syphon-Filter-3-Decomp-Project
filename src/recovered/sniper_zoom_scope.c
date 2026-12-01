#include "sf3/recovered.h"

uint32_t SniperModeHasZoomScope(const uint8_t *owner)
{
    const uint8_t *state =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x20);
    uint32_t mode = *(const uint32_t *)(state + 0x21c);
    return mode - 2 < 2;
}

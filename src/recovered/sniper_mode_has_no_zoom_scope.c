#include "sf3/recovered.h"

/* SniperModeHasNoZoomScope: AUTHORED name (guess). SF3-only routine with no SF2/SF1 counterpart: it sits between
 * SniperModeHasScope and iTargetProbDistance, where SF2's SYPHON.MAP has nothing. It is the negation of
 * SniperModeHasZoomScope: true unless the owner's sniper mode (owner+0x20 -> +0x21c) is 2 or 3. */
uint32_t SniperModeHasNoZoomScope(const uint8_t *owner)
{
    const uint8_t *state =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x20);
    uint32_t mode = *(const uint32_t *)(state + 0x21c);
    return !(mode - 2 < 2);
}
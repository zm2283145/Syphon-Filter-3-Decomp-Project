#include "sf3/recovered.h"

void EGSDisplayRequestAnimateHMD(SfHmdRequestView *display)
{
    const SfHmdRequestStateView *state =
        (const SfHmdRequestStateView *)(uintptr_t)display->state_10;
    uint32_t flags = state->flags_28;

    if ((flags & 0x00400000u) && display->pointer_18 && display->pointer_24 &&
        !(display->flags_08 & 8u) && !(flags & 0x02000000u)) {
        EGSDisplayAnimateHMD(display);
    }
}

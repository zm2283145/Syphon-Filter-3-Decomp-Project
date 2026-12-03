#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80104F28); names from the SF2 SYPHON.MAP. */

void snd_RemoveEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *prev, *next;
    if (event && *(int16_t *)(event + 0x14)) {
        prev = (uint8_t *)(uintptr_t)*(SfAddress *)event;
        if (prev)
            *(SfAddress *)(prev + 4) = *(SfAddress *)(event + 4);
        else
            gEventListHead = *(SfAddress *)(event + 4);
        next = (uint8_t *)(uintptr_t)*(SfAddress *)(event + 4);
        if (next)
            *(SfAddress *)next = *(SfAddress *)event;
        *(int16_t *)(event + 0x14) = 0;
        *(SfAddress *)event = 0;
        *(SfAddress *)(event + 4) = 0;
    }
}

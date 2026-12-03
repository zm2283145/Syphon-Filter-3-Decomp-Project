#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80104FE4); names from the SF2 SYPHON.MAP. */

extern SfAddress gMIDIListHead;
extern SfAddress gEventListHead;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;

void snd_StartEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *walk = (uint8_t *)(uintptr_t)gEventListHead;
    gLockoutEventProcessing = 1;
    if (walk != event && *(SfAddress *)event == 0) {
        *(SfAddress *)(event + 4) = 0;
        if (walk == 0) {
            gEventListHead = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = 0;
        } else {
            while (*(SfAddress *)(walk + 4))
                walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 4);
            *(SfAddress *)(walk + 4) = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = (SfAddress)(uintptr_t)walk;
        }
    }
    gLockoutEventProcessing = 0;
}

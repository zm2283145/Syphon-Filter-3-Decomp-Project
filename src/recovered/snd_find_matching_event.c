#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80105048); names from the SF2 SYPHON.MAP. */
extern uint32_t gLockoutEventProcessing;

uint8_t *snd_FindMatchingEvent(uint32_t handle, uint32_t sound, int16_t kind)
{
    extern SfAddress gEventListHead;
    uint8_t *event;
    for (event = (uint8_t *)(uintptr_t)gEventListHead; event; event = (uint8_t *)(uintptr_t)*(SfAddress *)(event + 4)) {
        if (*(uint32_t *)(event + 8) == handle && *(uint32_t *)(event + 0x0c) == sound &&
            *(int16_t *)(event + 0x14) == kind) {
            gLockoutEventProcessing = 1;
            return event;
        }
    }
    return 0;
}

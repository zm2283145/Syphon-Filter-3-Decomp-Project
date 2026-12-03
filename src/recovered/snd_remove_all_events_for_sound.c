#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x801050B4); names from the SF2 SYPHON.MAP. */
extern uint32_t gLockoutEventProcessing;

void snd_RemoveAllEventsForSound(uint32_t handle, uint32_t sound)
{
    extern SfAddress gEventListHead;
    void snd_RemoveEvent(uint8_t *event);
    uint8_t *event, *next;
    if (handle) {
        next = (uint8_t *)(uintptr_t)gEventListHead;
        gLockoutEventProcessing = 1;
        event = next;
        if (next) {
            do {
                next = (uint8_t *)(uintptr_t)*(SfAddress *)(next + 4);
                if (*(uint32_t *)(event + 8) == handle && *(uint32_t *)(event + 0x0c) == sound) {
                    snd_RemoveEvent(event);
                }
#ifdef SF_PS1_MATCHING
                __asm__ volatile ("");
#endif
                event = next;
            } while (next);
        }
        gLockoutEventProcessing = 0;
    }
}

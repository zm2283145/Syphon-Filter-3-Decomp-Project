#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80104F98); names from the SF2 SYPHON.MAP. */

extern SfAddress gMIDIListHead;
extern SfAddress gEventListHead;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;

uint8_t *snd_GetFreeEvent(void)
{
    /* Byte view of gEventList (36-byte records). */
    extern uint8_t gEventListBytes[] __asm__("gEventList");
    uint8_t *event;
    int32_t i;
    if (gSEventsPaused)
        return 0;
    for (i = 0, event = gEventListBytes; i < 32; i++, event += 36) {
        if (*(int16_t *)(event + 0x14) == 0)
            return event;
    }
    return 0;
}

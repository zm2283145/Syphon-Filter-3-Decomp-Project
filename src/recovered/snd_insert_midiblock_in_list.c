#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_bank.c, SF2 retail 0x800FC948); names from the SF2 SYPHON.MAP. */

extern SfAddress gMIDIListHead;
extern SfAddress gEventListHead;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;

void snd_InsertMIDIBlockInList(uint8_t *block)
{
    uint8_t *walk;
    if (gMIDIListHead == 0) {
        gMIDIListHead = (SfAddress)(uintptr_t)block;
    } else {
        for (walk = (uint8_t *)(uintptr_t)gMIDIListHead; *(SfAddress *)(walk + 0x0c); walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x0c))
            ;
        *(SfAddress *)(walk + 0x0c) = (SfAddress)(uintptr_t)block;
    }
}

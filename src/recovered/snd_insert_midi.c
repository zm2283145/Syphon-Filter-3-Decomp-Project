#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FDC04); names from the SF2 SYPHON.MAP. */

void snd_InsertMIDI(uint8_t *stream)
{
    extern SfAddress gMIDIPlayList;
    uint8_t *head = (uint8_t *)(uintptr_t)gMIDIPlayList;
    uint8_t *walk;
    *(SfAddress *)(stream + 0xa4) = 0;
    if (head == 0) {
        gMIDIPlayList = (SfAddress)(uintptr_t)stream;
    } else {
        for (walk = head; *(SfAddress *)(walk + 0xa4); walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0xa4))
            ;
        *(SfAddress *)(walk + 0xa4) = (SfAddress)(uintptr_t)stream;
    }
}

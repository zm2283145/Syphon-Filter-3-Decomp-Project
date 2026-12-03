#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_bank.c, SF2 retail 0x800FC814); names from the SF2 SYPHON.MAP. */
extern SfAddress gMIDIListHead;

void snd_UnregisterMIDI(uint8_t *block)
{
    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    extern uint32_t sf_midi_unregistering_word;
    void snd_MIDIStreamGone(uint8_t *stream);
    SfMultiMIDIBlock *multi;
    uint8_t *head, *walk;
    int32_t i;
    if (sf_midi_unregistering_word == 0)
        snd_MIDIStreamGone(block);
    if (*(uint32_t *)block == 0x44494D4D) {
        sf_midi_unregistering_word = 1;
        multi = (SfMultiMIDIBlock *)block;
        for (i = 0; i < multi->count_07; i++)
            snd_UnregisterMIDI((uint8_t *)(uintptr_t)multi->blocks_10[i]);
        sf_midi_unregistering_word = 0;
    }
    head = (uint8_t *)(uintptr_t)gMIDIListHead;
    if (head) {
        if (head == block) {
            gMIDIListHead = *(SfAddress *)(block + 0x0c);
        } else {
            for (walk = head; *(SfAddress *)(walk + 0x0c) != (SfAddress)(uintptr_t)block; walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x0c))
                ;
            *(SfAddress *)(walk + 0x0c) = *(SfAddress *)(block + 0x0c);
        }
    }
}

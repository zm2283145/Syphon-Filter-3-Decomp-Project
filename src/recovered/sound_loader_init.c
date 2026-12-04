#include "sf3/recovered.h"

void snd_InitLoader(void)
{
    gTransfering = 0;
    sf3_sound_transfer_callback = 0;
    sf3_sound_bank_head = 0;
    gMIDIListHead = 0;
}

#include "sf3/recovered.h"

void snd_InitLoader(void)
{
    sf3_sound_transferring = 0;
    sf3_sound_transfer_callback = 0;
    sf3_sound_bank_head = 0;
    sf3_sound_midi_head = 0;
}

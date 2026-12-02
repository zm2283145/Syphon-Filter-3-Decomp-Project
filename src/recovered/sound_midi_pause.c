#include "sf3/recovered.h"

extern uint32_t sf3_midi_pause_word;

void snd_PauseAllMIDIStreams(void)
{
    sf3_midi_pause_word = 1;
}

void snd_UnpauseAllMIDIStreams(void)
{
    sf3_midi_pause_word = 0;
}

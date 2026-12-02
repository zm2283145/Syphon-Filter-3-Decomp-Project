#include "sf3/recovered.h"

extern uint32_t sf3_event_processing_lock_word;
extern uint32_t sf3_sound_event_pause_word;

void snd_UnlockEventProcessing(void)
{
    sf3_event_processing_lock_word = 0;
}

void snd_PauseAllSoundEvents(void)
{
    sf3_sound_event_pause_word = 1;
}

void snd_UnpauseAllSoundEvents(void)
{
    sf3_sound_event_pause_word = 0;
}

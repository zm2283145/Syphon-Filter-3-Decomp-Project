#include "sf3/recovered.h"

extern uint32_t sf3_event_processing_lock_word;
extern uint32_t gSEventsPaused;

void snd_UnlockEventProcessing(void)
{
    sf3_event_processing_lock_word = 0;
}

void snd_PauseAllSoundEvents(void)
{
    gSEventsPaused = 1;
}

void snd_UnpauseAllSoundEvents(void)
{
    gSEventsPaused = 0;
}

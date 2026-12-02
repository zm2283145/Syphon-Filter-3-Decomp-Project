#include "sf3/recovered.h"

uint32_t snd_GetTick(void)
{
    extern uint32_t sf_sound_tick_word;
    return sf_sound_tick_word;
}

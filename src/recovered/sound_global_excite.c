#include "sf3/recovered.h"

extern int32_t sf3_sound_excite_word;

void snd_SetGlobalExcite(int32_t value)
{
    if (value >= 128)
        value = 127;
    if (value < 0)
        value = 0;
    sf3_sound_excite_word = value;
}

int32_t snd_GetGlobalExcite(void)
{
    return sf3_sound_excite_word;
}

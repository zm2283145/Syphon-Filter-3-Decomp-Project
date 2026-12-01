#include "sf3/recovered.h"

int32_t snd_GetDopplerPitchMod(int32_t value)
{
    return (value * 3 * 127 * 4) / 741;
}

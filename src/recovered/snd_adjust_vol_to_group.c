#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800FBF64); names from the SF2 SYPHON.MAP. */

int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group)
{
    extern int32_t gMasterVol[];
    int32_t level = volume * gMasterVol[group] / 127;
    int32_t sign = 1;
    if (level < 0)
        sign = -1;
    level = level * level / 16383 * sign;
    return level;
}

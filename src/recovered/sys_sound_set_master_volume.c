#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008CC70); names from the SF2 SYPHON.MAP. */

void SysSoundSetMasterVolume(int32_t index, int32_t volume)
{
    extern int8_t mMstrVol[];
    extern void snd_SetMasterVolume(int32_t, int32_t);
    if (volume <= 0)
        volume = 1;
    else if (volume >= 0x80)
        volume = 0x7F;
    mMstrVol[index] = volume;
    snd_SetMasterVolume(index, volume);
}

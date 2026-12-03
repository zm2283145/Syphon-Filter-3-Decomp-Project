#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800FD8CC); names from the SF2 SYPHON.MAP. */

void snd_SetXAVolPan(int32_t volume, int32_t pan)
{
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    int16_t level[2];
    if (pan == -2)
        pan = gCurrentXAPan;
    if (volume == -2)
        volume = gCurrentXAVol;
    level[1] = 0;
    level[0] = 0;
    snd_MakeVolumes(127, volume, pan, 127, 0, 127, 0, level);
    level[0] = snd_AdjustVolToGroup(level[0], gCurrentXAVolGroup) * 2;
    level[1] = snd_AdjustVolToGroup(level[1], gCurrentXAVolGroup) * 2;
    SpuSetCommonCDVolume(level[0], level[1]);
    gCurrentXAVol = volume;
    gCurrentXAPan = pan;
}

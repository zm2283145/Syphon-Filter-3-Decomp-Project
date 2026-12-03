#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800FBAE4); names from the SF2 SYPHON.MAP. */

void snd_SetMasterVolume(int32_t group, int32_t volume)
{
    extern int32_t gMasterVol[];
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void snd_AdjustAllChannelsMasterVolume(int32_t volume, int32_t group);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonMasterVolume(int16_t left, int16_t right);
    int16_t level[2];
    if (volume > 127)
        volume = 127;
    if (volume < 0)
        volume = 0;
    if (group != 3) {
        gMasterVol[group] = volume;
        snd_AdjustAllChannelsMasterVolume(volume, group);
        if (group == gCurrentXAVolGroup) {
            snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, level);
            level[0] = snd_AdjustVolToGroup(level[0], group) * 2;
            level[1] = snd_AdjustVolToGroup(level[1], group) * 2;
            SpuSetCommonCDVolume(level[0], level[1]);
        }
    } else {
        SpuSetCommonMasterVolume(volume * 129, volume * 129);
    }
}

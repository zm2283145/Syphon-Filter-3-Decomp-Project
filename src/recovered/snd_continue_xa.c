#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F9830); names from the SF2 SYPHON.MAP. */

void snd_ContinueXA(void)
{
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_position_word;
    extern uint32_t sf_xa_reverb_word;
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t done_lag;
    extern SfAddress oldreadycallback;
    extern uint8_t snd_XAReadyCallback[];
    extern uint8_t gIndex;
    extern uint32_t gStartPos;
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void SpuSetCommonCDMix(int32_t mix);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonCDReverb(int32_t on);
    SfAddress CdReadyCallback(SfAddress callback);
    void snd_PlayXA_LL(uint8_t mode, uint32_t sector);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    int16_t level[2];
    uint8_t mode[4];
    uint8_t filter[4];
    int16_t first[2];
    SfAddress previous;
    if (sf_xa_word_8011F3A4) {
        if (sf_xa_prepared_word == 0) {
            done_lag = 0;
            sf_xa_half_8011F3AC = 0;
            previous = CdReadyCallback((SfAddress)(uintptr_t)snd_XAReadyCallback);
            if (previous != (SfAddress)(uintptr_t)snd_XAReadyCallback)
                oldreadycallback = previous;
            mode[0] = 0xc8;
            CdControlB(0x0e, mode, 0);
            sf_xa_prepared_word = 1;
            filter[0] = 1;
            filter[1] = gIndex;
            first[1] = 0;
            first[0] = 0;
            CdControlF(0x0d, filter);
            SpuSetCommonCDMix(1);
            snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, first);
            first[0] = snd_AdjustVolToGroup(first[0], gCurrentXAVolGroup) * 2;
            first[1] = snd_AdjustVolToGroup(first[1], gCurrentXAVolGroup) * 2;
            SpuSetCommonCDVolume(first[0], first[1]);
            if (sf_xa_reverb_word)
                SpuSetCommonCDReverb(1);
            else
                SpuSetCommonCDReverb(0);
        }
        snd_PlayXA_LL(6, gStartPos + (sf_xa_position_word << 5));
        snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, level);
        level[0] = snd_AdjustVolToGroup(level[0], gCurrentXAVolGroup) * 2;
        level[1] = snd_AdjustVolToGroup(level[1], gCurrentXAVolGroup) * 2;
        SpuSetCommonCDVolume(level[0], level[1]);
        sf_xa_word_8011F3A4 = 0;
    }
}

#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F97B0); names from the SF2 SYPHON.MAP. */

void snd_PauseXA(int32_t release)
{
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t sf_xa_word_8011F3A4;
    extern SfAddress oldreadycallback;
    void SpuSetCommonCDMix(int32_t mix);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    SfAddress CdReadyCallback(SfAddress callback);
    uint8_t mode[4];
    if (sf_xa_playing_word) {
        CdControlF(9, 0);
        SpuSetCommonCDVolume(0, 0);
        sf_xa_word_8011F3A4 = 1;
        sf_xa_playing_word = 0;
        if (release) {
            CdReadyCallback(oldreadycallback);
            mode[0] = 0x80;
            CdControlF(0x0e, mode);
            sf_xa_prepared_word = 0;
            SpuSetCommonCDMix(0);
        }
    }
}

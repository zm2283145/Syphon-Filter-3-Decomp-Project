#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F9368); names from the SF2 SYPHON.MAP. */

void snd_PrepareXA(void)
{
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t sf_xa_word_8011F3A4;
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t done_lag;
    extern SfAddress oldreadycallback;
    extern uint8_t snd_XAReadyCallback[];
    void snd_ClearXACue(void);
    void SpuSetCommonCDMix(int32_t mix);
    SfAddress CdReadyCallback(SfAddress callback);
    int32_t CdControlB(uint8_t command, const uint8_t *parameters, uint8_t *result);
    uint8_t mode[4];
    SfAddress previous;
    if (sf_xa_prepared_word == 0) {
        done_lag = 0;
        sf_xa_half_8011F3AC = 0;
        previous = CdReadyCallback((SfAddress)(uintptr_t)snd_XAReadyCallback);
        if (previous != (SfAddress)(uintptr_t)snd_XAReadyCallback)
            oldreadycallback = previous;
        mode[0] = 0xc8;
        CdControlB(0x0e, mode, 0);
        snd_ClearXACue();
        sf_xa_playing_word = 0;
        sf_xa_word_8011F3A4 = 0;
        sf_xa_prepared_word = 1;
        SpuSetCommonCDMix(1);
    }
}

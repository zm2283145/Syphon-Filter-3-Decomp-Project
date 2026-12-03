#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F9A10); names from the SF2 SYPHON.MAP. */

void snd_StopXA(void)
{
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_playing_word;
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void snd_ClearXACue(void);
    sf_xa_word_8011F3A4 = 0;
    sf_xa_playing_word = 0;
    SpuSetCommonCDVolume(0, 0);
    CdControlF(9, 0);
    snd_ClearXACue();
}

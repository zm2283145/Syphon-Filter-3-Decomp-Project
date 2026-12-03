#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F9F10); names from the SF2 SYPHON.MAP. */

void snd_PlayXA_LL(uint8_t mode, uint32_t sector)
{
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t done_lag;
    uint8_t position[4];
    snd_CDLongToPos(sector, position);
    sf_xa_half_8011F3AC = 0;
    CdControlF(mode, position);
    sf_xa_word_8011F3A4 = 0;
    sf_xa_playing_word = 1;
    done_lag = 0;
}

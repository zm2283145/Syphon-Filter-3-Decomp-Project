#include "sf3/recovered.h"

/* snd_SetXAStreamMode: GUESSED name (SF3-only 989snd setter before snd_PlaySoundVolPan); 989snd compiler gcc-2.8.1-psx (2.7.2-psx gives the same bytes). */

/* snd_SetXAStreamMode: GUESSED name (SF3-only 989snd setter before snd_PlaySoundVolPan, no SYPHON.MAP counterpart); stores
 * the mode word that snd_XAReadyCallback reads (sf_xa_word_8011F3BC, the name used by the SF2-ported XA sources). */
extern uint32_t sf_xa_word_8011F3BC;

void snd_SetXAStreamMode(uint32_t mode)
{
    sf_xa_word_8011F3BC = mode;
}
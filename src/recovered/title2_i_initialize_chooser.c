/* SF3 retail BIN/TITLE2.OVL +0x7718: iInitializeChooser. Ported from the SF2 recovered
 * src/recovered/title_overlay_round11.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iInitializeChooser(void)
{
    extern int32_t titleModeWord;
    titleModeWord = 1;
}

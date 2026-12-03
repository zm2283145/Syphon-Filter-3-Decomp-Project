/* SF3 retail BIN/INIT.OVL +0x9E24: AckVram. Ported from the SF2 recovered
 * src/recovered/overlay_init_round2.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void AckVram(void)
{
    extern uint8_t vramLoaded;
    vramLoaded = 1;
}

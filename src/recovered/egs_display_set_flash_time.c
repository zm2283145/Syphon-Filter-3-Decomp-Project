#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_set_flash_time.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSDisplaySetFlashTime(int t)
{
    extern int gFlashEffect;
    extern int gFlashIntensity[];
    gFlashEffect = t;
    gFlashIntensity[0] = 120;
}

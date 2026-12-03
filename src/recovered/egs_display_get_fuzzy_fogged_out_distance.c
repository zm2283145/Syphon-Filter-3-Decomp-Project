#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_get_fuzzy_fogged_out_distance.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned int EGSDisplayGetFuzzyFoggedOutDistance(void)
{
    extern unsigned int gTerrainFog;
    unsigned int fog = gTerrainFog;
    unsigned int near = fog & 0xffff;
    unsigned int shift = (fog >> 16) - 1;
    unsigned int dist = near + ((4096 - near) >> shift);
    if (near >= 4096)
        return 15000;
    return dist + (dist >> 2);
}

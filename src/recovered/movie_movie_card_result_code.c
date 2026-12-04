/* SF3 retail BIN/MOVIE.OVL +0x2E7C. Authored counterpart name from the SF2 recovered source.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb4.c (MIT). */
#include "sf2/recovered.h"

int32_t movieCardResultCode(int32_t status)
{
    int32_t result = 0;
    switch (status) {
    case 0:
        break;
    case 2:
        result = 1;
        break;
    default:
        result = status | 0x8000;
        break;
    case 4:
        result = 3;
        break;
    case 1:
        result = 2;
        break;
    }
    return result;
}

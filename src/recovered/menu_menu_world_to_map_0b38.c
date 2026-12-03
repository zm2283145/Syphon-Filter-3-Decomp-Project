/* SF3 retail BIN/MENU.OVL +0xB38. Name is a guess: packs a world X/Z position into map
 * coordinates using one of two scales split at Z = -5000. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0B38(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    if (position[2] > -5000) {
        a = position[2] / 31 - 69;
        b = position[0] / 35 - 5;
    } else {
        a = position[2] / 64 + 328;
        b = position[0] / 68 - 2;
    }
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

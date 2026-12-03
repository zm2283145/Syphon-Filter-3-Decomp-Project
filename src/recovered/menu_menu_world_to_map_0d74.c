/* SF3 retail BIN/MENU.OVL +0xD74. Name is a guess: packs a world position into map
 * coordinates with two scales split at Y = -400. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0D74(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    if (position[1] > -400) {
        a = position[0] / 42 - 70;
        b = position[2] / -42 + 23;
    } else {
        a = position[0] / 59 - 177;
        b = position[2] / -58 + 38;
    }
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

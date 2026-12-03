/* SF3 retail BIN/MENU.OVL +0x54C. Name is a guess: packs a world position into map
 * coordinates. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_054C(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[0] / 37 - 24;
    b = position[2] / -37 - 104;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

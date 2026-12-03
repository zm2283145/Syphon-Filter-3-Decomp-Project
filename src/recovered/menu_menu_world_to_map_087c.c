/* SF3 retail BIN/MENU.OVL +0x87C. Name is a guess: packs a world position into map
 * coordinates. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_087C(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[2] / 54 - 51;
    b = position[0] / 56 + 21;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

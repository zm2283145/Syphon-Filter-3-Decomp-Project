/* SF3 retail BIN/MENU.OVL +0xA74. Name is a guess: packs a world X/Z position into map
 * coordinates (x / -88 - 38 low half, z / 98 - 84 high half). */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0A74(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[0] / -88 - 38;
    b = position[2] / 98 - 84;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

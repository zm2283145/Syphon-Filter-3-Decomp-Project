#include "sf3/recovered.h"

/* FindSectorInNewMap: SYPHON.MAP name (ported from SF2/SF1). */

int32_t FindSectorInNewMap(int16_t sector, uint8_t * map, uint8_t flag)
{
    int32_t i = 0;
    for (;;) {
        int16_t v = *map;
        if (v == 0xFF || i == 14 || (flag == 0 && v == 0xFE))
            return 0;
        if (v == sector)
            return 1;
        map++;
        i++;
    }
}

#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: unless the gobj class flag 0x1000000 is set, clamps value to GobjGetInfoField2(gobj) + offset when that is positive. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetInfoField2(uint8_t *gobj);

int32_t GobjClampByInfoField2(uint8_t *gobj, int32_t value, int32_t offset)
{
    int32_t limit;
    if (!(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 0x14) & 0x1000000)) {
        limit = GobjGetInfoField2(gobj);
        if (limit > 0) {
            limit += offset;
            if (limit > 0 && limit < value)
                value = limit;
        }
    }
    return value;
}
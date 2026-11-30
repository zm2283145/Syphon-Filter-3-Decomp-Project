#include "sf3/recovered.h"

uint32_t IsWideDoor(const uint8_t *gobj)
{
    SfAddress model = *(const SfAddress *)(gobj + 8);
    int32_t width;
    int32_t depth;
    uint32_t wide;
    gobj = (const uint8_t *)(uintptr_t)
           *(const SfAddress *)(uintptr_t)(model + 0x10);
    width = *(const int32_t *)(gobj + 0x10) - *(const int32_t *)gobj;
    wide = 0;
    if (width >= 225) {
        wide = 1;
    } else {
        depth = *(const int32_t *)(gobj + 0x18) -
                *(const int32_t *)(gobj + 8);
        if (depth >= 225)
            wide = 1;
    }
    return wide;
}

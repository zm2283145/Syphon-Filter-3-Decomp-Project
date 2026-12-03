#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: sort depth = view depth*3/16 + EGSDisplayHMDSortOffset, clamped by GobjClampByInfoField2 when the gobj has an info record. Compiled with gcc-2.7.2-psx. */

int32_t GobjClampByInfoField2(uint8_t *gobj, int32_t value, int32_t offset);

int32_t GobjDisplaySortDepth(const uint8_t *camera, uint8_t *gobj, uint8_t *view)
{
    int16_t offset = EGSDisplayHMDSortOffset(camera, *(uint8_t **)(gobj + 8));
    int32_t depth = *(int32_t *)(view + 8) * 3 / 16 + offset;
    if (gobj && *(uint8_t **)(gobj + 0x0c) && *(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x160))
        depth = GobjClampByInfoField2(gobj, depth, -1);
    return depth;
}
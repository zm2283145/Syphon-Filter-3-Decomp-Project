#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round63.c and
 * overlay_init_round65.c (2026 Timur Gagiev); see the project LICENSE. */

void ObjectMakeMinimumBox(int32_t *object, int32_t minX, int32_t minY, int32_t minZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (diff < minX) {
        diff = (minX - diff) >> 1;
        object[0] -= diff;
        object[4] += diff;
    }
    if (object[5] - object[1] < minY) {
        half = (minY - (object[5] - object[1])) >> 1;
        object[1] -= half;
        object[5] += half;
    }
    if (object[6] - object[2] < minZ) {
        half = (minZ - (object[6] - object[2])) >> 1;
        object[2] -= half;
        object[6] += half;
    }
}


void ObjectMakeMaximumBox(int32_t *object, int32_t maxX, int32_t maxY, int32_t maxZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (maxX < diff) {
        diff = (diff - maxX) >> 1;
        object[0] += diff;
        object[4] -= diff;
    }
    if (maxY < object[5] - object[1]) {
        half = ((object[5] - object[1]) - maxY) >> 1;
        object[1] += half;
        object[5] -= half;
    }
    if (maxZ < object[6] - object[2]) {
        half = ((object[6] - object[2]) - maxZ) >> 1;
        object[2] += half;
        object[6] -= half;
    }
}

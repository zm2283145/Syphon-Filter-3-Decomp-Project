/* SF3 MAIN 0x8009AE2C: ported from SF2 src/recovered/sf2_sweep_round11.c (LOSGetSortOrder) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* LOSGetSortOrder: Finds the nearest line-of-sight hits ahead of and behind the end point and picks the sort order for the gap between them. */
int LOSGetSortOrder(void)
{
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern uint8_t *losHitsSorted[];
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    int32_t behind = -1;
    int32_t ahead = -1;
    int16_t near = 0;
    int16_t far = 0;
    uint32_t i;
    int32_t ref = losEndPointZ - 16;

    for (i = 0; i < losSortedCount; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t z = *(int32_t *)(hit + 4);

        if (ref < z) {
            if (*(int32_t *)(hit + 20) < 500) {
                ahead = z;
                break;
            }
        } else if (z < ref) {
            uint8_t ok = 1;

            if (*(int32_t *)(hit + 8) == 1) {
                uint8_t *o = *(uint8_t **)(gGobjArray_l[0][*(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3FF] + 8);
                int32_t r = (o[10] & 0x20) || (*(int32_t *)(*(uint8_t **)(o + 16) + 40) & 0x8000);
                ok = r;
            }
            if (ok)
                behind = *(int32_t *)(hit + 4);
        }
    }
    if (behind >= 0 && ref - behind < 500)
        near = behind;
    if (ahead >= 0 && ahead - ref < 500)
        far = ahead;
    if (far != 0 && near != 0) {
        int32_t gap = far - near;
        int32_t level;
        int32_t d1, d0, step, r;
        uint8_t closer;

        if (gap < 90)
            return 0;
        level = gap < 150 ? 3 : gap < 500 ? 2 : gap < 800;
        d1 = far - ref;
        d0 = ref - near;
        closer = d0 < d1;
        step = 20 >> level;
        if ((d1 - d0 >= 0 ? d1 - d0 : d0 - d1) < 10)
            return 0;
        if (level == 3 && !closer)
            return -3;
        r = step;
        if (!closer)
            r = -r;
        return r;
    }
    if (near != 0 && ref - near < 125)
        return 20;
    return -20;
}

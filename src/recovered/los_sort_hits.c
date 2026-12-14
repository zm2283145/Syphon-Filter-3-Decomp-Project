/* LOSSortHits: ported from SF2 src/recovered/sf2_sweep_round9.c (SF2 0x8009AA5C, 568 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x8009D244 twin; body unchanged. */
#include "sf2/recovered.h"

/* LOSSortHits: Recomputes each LOS hit depth, drops hits nearer than the D_8011F1C4 minimum, adjusts object hits from their gobj and bubble-sorts the kept hits by depth. */
void LOSSortHits(void)
{
    typedef struct SfLosHit {
        uint32_t pad_00;
        uint32_t z;
        int32_t type;
        uint8_t pad_0c[20];
        int32_t point[3];
        uint8_t pad_2c[28];
        uint8_t *owner;
        uint8_t pad_4c[4];
    } SfLosHit;
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
    extern SfLosHit *losHitsSorted[];
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t D_8011F1C4 __asm__("D_80121EF8");
    extern uint8_t gEGSIdentityMatrix[];
    extern void LOSSetupGTE(void *matrix);
    extern uint32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
    SfLosHit *hit;
    SfLosHit *a;
    SfLosHit *b;
    uint8_t *runtime;
    int32_t *t;
    uint32_t i;
    uint32_t swapped;
    uint8_t is_object;

    sfLosSortedCount = 0;
    LOSSetupGTE(gEGSIdentityMatrix);
    for (i = 0; i < losHitCount; i++) {
        hit = &losHitArray[i];
        is_object = (uint32_t)(hit->type - 1) < 2;
        hit->z = LOSCalculateZ(hit->point[0], hit->point[1], hit->point[2]);
        if (D_8011F1C4 != 0 && (hit->type != 0 ? hit->z + 27 : hit->z) < D_8011F1C4)
            continue;
        if (is_object) {
            runtime = gGobjArray[*(uint16_t *)(hit->owner + 20) & 0x3FF];
            if (runtime != 0) {
                if ((uint32_t)(runtime[38] - 1) < 2) {
                    t = (int32_t *)(*(uint8_t **)(*(uint8_t **)(runtime + 8) + 12) + 20);
                    hit->z = LOSCalculateZ(t[0], -t[1], t[2]);
                } else if (hit->z > 32) {
                    hit->z -= 32;
                }
            }
        }
        if (hit->z != 0)
            losHitsSorted[sfLosSortedCount++] = &losHitArray[i];
    }
    if (sfLosSortedCount < 2)
        return;
    swapped = sfLosSortedCount;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < sfLosSortedCount - 1; i++) {
            a = losHitsSorted[i];
            b = losHitsSorted[i + 1];
            if (a->z > b->z) {
                swapped++;
                losHitsSorted[i] = b;
                losHitsSorted[i + 1] = a;
            }
        }
    }
}

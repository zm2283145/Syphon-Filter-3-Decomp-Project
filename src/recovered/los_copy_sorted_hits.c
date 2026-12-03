#include "sf3/recovered.h"

/* LOSCopySortedHits: GUESSED name (SF3-only routine between iCobjRemove and CobjAddBulletCollisionBoxGobj, no SYPHON.MAP counterpart); globals losSortedCount/losHitsSorted as in los_process_hits.c. */

/* GUESSED name: SF3-only routine (between iCobjRemove and CobjAddBulletCollisionBoxGobj, no SYPHON.MAP counterpart).
 * Copies up to six sorted LOS hits (losHitsSorted / losSortedCount, see los_process_hits.c), skipping hits closer
 * than 2 units to the previous one, into a 40-byte-record list at +0x110 of the given result block. */
typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
typedef struct SfLosSortedHit {
    int32_t id_00;
    int32_t distance_04;
    uint8_t pad_08[8];
    SfLosVec4 normal_10;
    SfLosVec4 point_20;
    uint8_t pad_30[0x18];
    int32_t data_48;
} SfLosSortedHit;
typedef struct SfLosHitRecord {
    int16_t id_00;
    int16_t distance_02;
    SfLosVec4 normal_04;
    SfLosVec4 point_14;
    int32_t data_24;
} SfLosHitRecord;
typedef struct SfLosHitList {
    uint8_t pad_00[0x10C];
    int32_t count_10c;
    SfLosHitRecord hits_110[6];
} SfLosHitList;

void LOSCopySortedHits(SfLosHitList *list)
{
    extern uint32_t losSortedCount;
    extern SfLosSortedHit *losHitsSorted[];
    int32_t last = 0;
    int32_t i;
    int32_t n = 0;

    for (i = 0; i < losSortedCount; i++) {
        SfLosSortedHit *hit;
        SfLosHitRecord *rec;

        if (i >= 6) {
            break;
        }
        hit = losHitsSorted[i];
        rec = &list->hits_110[n];
        if (last + 2 < hit->distance_04) {
            int32_t id = hit->id_00;

            last = hit->distance_04;
            rec->distance_02 = last;
            rec->id_00 = id;
            rec->normal_04 = hit->normal_10;
            rec->point_14 = hit->point_20;
            rec->data_24 = hit->data_48;
            n++;
        }
    }
    list->count_10c = i;
}
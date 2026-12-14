#include "sf3/recovered.h"

/* LOSVerifyHits: SYPHON.MAP name by position and role (SF2 LOSVerifyHits 0x8009AC94 = this front half + iLOSVerifyHits; called from GTELOSFinish, followed by AnimFaceCalculateUnitNormal). Callee 0x8009D244 LOSSortHits by SF2 map order, 0x8009D47C iLOSVerifyHits is a guessed name; globals losResultCount 0x8012268C and losMaxDistance 0x801226BC are guessed names. Copies the nearest sorted hit into the LOS request. The block-scope alias of losHitsSorted keeps gcc from reusing the pointer loaded for the test, as retail reloads it. */

typedef struct SfLosVec { int32_t x, y, z, w; } SfLosVec;
typedef struct SfLosFace { int32_t w[5]; } SfLosFace;
typedef struct SfLosHit {
    uint8_t *gobj_00;
    uint32_t distance_04;
    uint8_t pad_08[8];
    SfLosVec normal_10;
    SfLosVec point_20;
    uint8_t pad_30[0x1C];
    SfLosFace *face_4c;
} SfLosHit;
typedef struct SfLosRequest {
    uint8_t pad_00[0xE8];
    uint32_t distance_e8;
    uint8_t hit_ec;
    uint8_t pad_ed[3];
    SfLosVec point_f0;
    SfLosVec normal_100;
    SfLosFace face_110;
} SfLosRequest;

void LOSVerifyHits(SfLosRequest *los)
{
    extern int32_t losResultCount;
    extern int32_t losSortedCount;
    extern int16_t losMaxDistance __asm__("losEndPointZ");
    extern SfLosHit *losHitsSorted;
    extern void LOSSortHits(SfLosRequest *los);
    extern void iLOSVerifyHits(void);

    losResultCount = 0;
    LOSSortHits(los);
    if (losSortedCount && losHitsSorted->distance_04 < losMaxDistance) {
        extern SfLosHit *sorted_hits __asm__("losHitsSorted");
        SfLosHit *hit = sorted_hits;
        los->hit_ec = 1;
        los->distance_e8 = hit->distance_04;
        los->face_110 = *hit->face_4c;
        los->point_f0 = hit->point_20;
        los->normal_100 = hit->normal_10;
    }
    iLOSVerifyHits();
}

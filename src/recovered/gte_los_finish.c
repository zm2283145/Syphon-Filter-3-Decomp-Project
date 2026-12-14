#include "sf3/recovered.h"

/* GTELOSFinish: name is a GUESS by position and role (SF2's GTELOSFinish at the same place is 672 bytes; SF3 split the face setup into iLOSSetupAnimFace). Intersects the LOS line with every candidate window face, records hits in losHitArray (max 20) and finishes with LOSVerifyHits. Global names losWindowCount/losHitCount/losHitArray follow the SF2 MAP; losWindowList, losAnimFace, losGobjFace, losLine are guesses. */

typedef struct SfLosWindow {
    uint8_t *poly_00;
    uint32_t *verts_04;
    uint8_t *gobj_08;
    int32_t data_0c;
} SfLosWindow;
typedef struct SfLosFaceBuf {
    uint8_t pad_00[0x14];
    int32_t count_14;
    uint32_t *vertex_18[4];
    uint8_t pad_28[0x28 - 0x28];
} SfLosFaceBuf;
typedef struct SfLosHitRec {
    uint8_t pad_00[8];
    int32_t data_08;
    int32_t type_0c;
    int32_t normal_10[4];
    int32_t point_20[4];
    uint8_t pad_30[0x18];
    uint8_t *gobj_48;
    uint8_t *poly_4c;
} SfLosHitRec;

void GTELOSFinish(uint8_t *los)
{
    extern uint32_t losWindowCount;
    extern uint32_t losHitCount;
    extern SfLosWindow losWindowList[];
    extern SfLosHitRec losHitArray[];
    extern SfLosFaceBuf losAnimFace;
    extern SfLosFaceBuf losGobjFace __asm__("tempAnimFace");
    extern uint8_t losLine[];
    extern void iLOSSetupAnimFace(SfLosWindow *window, SfLosFaceBuf *face);
    extern void TransformGobjFaceToWorld(SfLosFaceBuf *src, void *matrix, SfLosFaceBuf *dst);
    extern int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(uint8_t *line, SfLosFaceBuf *face, int32_t *point, int32_t *normal);
    extern void LOSVerifyHits(uint8_t *los);
    SfLosWindow *window;
    SfLosFaceBuf *face;
    SfLosHitRec *hit;
    uint8_t *poly;
    uint32_t i;
    int32_t count;

    for (i = 0; i < losWindowCount; i++) {
        face = &losAnimFace;
        window = &losWindowList[i];
        hit = &losHitArray[losHitCount];
        if (window->gobj_08)
            face = &losGobjFace;
        poly = window->poly_00;
        count = 3;
        if (*(int32_t *)poly < 0)
            count = 4;
        iLOSSetupAnimFace(window, &losAnimFace);
        if (window->gobj_08) {
            face->count_14 = count;
            TransformGobjFaceToWorld(&losAnimFace, *(void **)(window->gobj_08 + 0xC), face);
        }
        if (!LOSGeometry_GetIntersectLine2AnimFacePlane(losLine, face, hit->point_20, hit->normal_10)) {
            hit->gobj_48 = window->gobj_08;
            hit->poly_4c = poly;
            hit->data_08 = window->data_0c;
            hit->type_0c = 0;
            if (losHitCount < 19)
                losHitCount++;
        }
    }
    LOSVerifyHits(los);
}

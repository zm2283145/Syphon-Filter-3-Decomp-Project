#include "sf3/recovered.h"

/* iCollisionGobjBasicUpdate_PathLegUpdate: SYPHON.MAP name by position (SF2 0x8008D274, same size and callees
 * OuterProduct0, GTEMath_VectorNormal, EGSGeometry_GetFuzzyDistancePoint2Point, EGSMath_VectorModulus,
 * EGSMathFIXDiv, ShadowCalculateProjectionMatrix). Updates a path leg (two end points at +0x44/+0x54): the leg
 * normal (up for vertical legs), the end nearer the given point (the lower end for vertical legs), the leg's
 * horizontal unit direction and length; stores end and normal in the owner's work block (+0x158 -> +0x78/+0x88)
 * and, when asked, recomputes the leg's projection matrix (+0x174) and its 'projection valid' flag. Field names are
 * authored. Draft by main-b (2 words); finished by claude match-main round 10: end and normal are one 32-byte
 * result record copied to the work block as a whole (separate locals let CSE keep &normal live into the projection
 * call). RETAIL NOTE: 'dir.y = dir.y' reproduces retail's reload/store of dir.y between the two EGSMathFIXDiv
 * calls (0x80094840 lw v1,0x54(sp) ... 0x8009484C sw v1,0x54(sp)); probably an X/Z scale macro with the same
 * vector as source and destination. */
typedef struct SfLegVec { int32_t x, y, z, pad; } SfLegVec;

typedef struct SfLegResult { SfLegVec end; SfLegVec normal; } SfLegResult;

extern const SfLegVec D_8010D770;
extern void OuterProduct0(SfLegVec *a, SfLegVec *b, SfLegVec *out);
extern void EGSMath_VectorModulus(SfLegVec *vector, int32_t *modulus);
extern int32_t ShadowCalculateProjectionMatrix(SfLegVec *normal, uint8_t *matrix);

void iCollisionGobjBasicUpdate_PathLegUpdate(uint8_t *gobj, uint8_t *owner, uint8_t *leg, uint8_t project,
                                             int32_t *point)
{
    SfLegVec a;
    SfLegVec b;
    SfLegResult r;
    SfLegVec dir;
    SfLegVec delta;
    SfLegVec perp;
    int32_t dist_a;
    int32_t dist_b;
    int32_t length;
    uint8_t *work;

    a = *(SfLegVec *)(leg + 68);
    b = *(SfLegVec *)(leg + 84);
    delta.x = b.x - a.x;
    delta.y = b.y - a.y;
    delta.z = b.z - a.z;
    if (delta.x == 0 && delta.z == 0) {
        r.normal.x = 0;
        r.normal.y = 4096;
        r.normal.z = 0;
        r.end.x = a.x;
        {
            int32_t y = a.y;
            if (b.y < y) {
                y = b.y;
            }
            r.end.y = y;
        }
        r.end.z = a.z;
    } else {
        perp.x = delta.z;
        perp.y = 0;
        perp.z = -delta.x;
        OuterProduct0(&delta, &perp, &r.normal);
        GTEMath_VectorNormal((uint32_t *)&r.normal, (uint32_t *)&r.normal);
        EGSGeometry_GetFuzzyDistancePoint2Point(&a.x, point, &dist_a);
        EGSGeometry_GetFuzzyDistancePoint2Point(&b.x, point, &dist_b);
        if (!(dist_a > dist_b)) {
            r.end = a;
        } else {
            r.end = b;
        }
    }
    dir.x = delta.x;
    dir.y = 0;
    dir.z = delta.z;
    EGSMath_VectorModulus(&dir, &length);
    if (length != 0) {
        dir.x = EGSMathFIXDiv(dir.x, length);
        dir.y = dir.y;
        dir.z = EGSMathFIXDiv(dir.z, length);
    } else {
        dir.x = 0;
        dir.y = 0;
        dir.z = 0;
    }
    work = *(uint8_t **)(owner + 344);
    length <<= 12;
    *(SfLegResult *)(work + 120) = r;
    *(int32_t *)(leg + 100) = length;
    *(SfLegVec *)(leg + 104) = dir;
    *(uint32_t *)(leg + 64) &= ~0x40;
    if (project) {
        SfLegVec up;
        SfLegVec *axis;

        up = D_8010D770;
        axis = &up;
        if (r.normal.y >= 2896)
            axis = &r.normal;
        ((struct { uint32_t low : 1; uint32_t valid : 1; uint32_t high : 30; } *)(leg + 64))->valid =
            ShadowCalculateProjectionMatrix(axis, leg + 372);
    }
}

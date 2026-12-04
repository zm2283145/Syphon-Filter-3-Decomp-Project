#include "sf3/recovered.h"

/* ShadowCalculateProjectionMatrix: SYPHON.MAP name (SF2 prototype 0x800AA240, same callees; rdata initial values referenced as guessed-name constants). */

/* ShadowCalculateProjectionMatrix (SYPHON.MAP name; SF2 prototype 0x800AA240, 1060 bytes, same callees
 * EGSGeometryINT_PointProjectOnPlaneAlongY and EGSMathFIX_VectorScaleToLength). Builds the matrix that projects
 * onto the plane with the given normal along Y: the X and Z unit axes are scaled down, dropped onto the plane (their
 * Y taken from the projection) and scaled back up; when both projections succeed the axes (clamped to a length of
 * 32358 when a component would overflow) and the normal become the matrix columns with a zero translation.
 * Returns whether the projection succeeded. Local names are authored. */

typedef struct SfSpVec { int32_t x, y, z, pad; } SfSpVec;
typedef struct SfSpPlane { SfSpVec point; SfSpVec normal; } SfSpPlane;
typedef struct SfSpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;

extern uint8_t EGSGeometryINT_PointProjectOnPlaneAlongY(SfSpVec *point, SfSpPlane *plane, int32_t *y);
extern void EGSMathFIX_VectorScaleToLength(SfSpVec *vector, int32_t length, SfSpVec *out);
/* The constant initial values (retail .rdata 0x8010E010 and 0x8010E110-0x8010E14F; names are guesses). */
extern const SfSpPlane mShadowZeroPlane;
extern const SfSpVec mShadowAxisY;
extern const SfSpVec mShadowAxisX;
extern const SfSpVec mShadowAxisZ;
extern const SfSpVec mShadowZero;

static inline uint8_t iShadowProjectAxis(SfSpVec *axis, SfSpVec *normal)
{
    SfSpPlane plane;
    int32_t y;
    uint8_t ok;

    axis->x /= 32;
    axis->y /= 32;
    axis->z /= 32;
    plane = mShadowZeroPlane;
    plane.normal = *normal;
    ok = EGSGeometryINT_PointProjectOnPlaneAlongY(axis, &plane, &y);
    axis->x = axis->x;
    axis->y = y;
    axis->z = axis->z;
    axis->x <<= 5;
    axis->y <<= 5;
    axis->z <<= 5;
    return ok;
}

uint8_t ShadowCalculateProjectionMatrix(SfSpVec *normal, SfSpMatrix *matrix)
{
    SfSpVec x = mShadowAxisX;
    SfSpVec y = mShadowAxisY;
    SfSpVec z = mShadowAxisZ;
    SfSpVec t = mShadowZero;
    uint8_t ok;

    ok = iShadowProjectAxis(&x, normal);
    if (ok) {
        ok = iShadowProjectAxis(&z, normal);
        if (ok) {
            y = *normal;
            if (x.x > 32358 || x.x < -32358 || x.y > 32358 || x.y < -32358 || x.z > 32358 || x.z < -32358)
                EGSMathFIX_VectorScaleToLength(&x, 32358, &x);
            if (z.x > 32358 || z.x < -32358 || z.y > 32358 || z.y < -32358 || z.z > 32358 || z.z < -32358)
                EGSMathFIX_VectorScaleToLength(&z, 32358, &z);
            matrix->m[0][0] = x.x;
            matrix->m[1][0] = x.y;
            matrix->m[2][0] = x.z;
            matrix->m[0][1] = y.x;
            matrix->m[1][1] = y.y;
            matrix->m[2][1] = y.z;
            matrix->m[0][2] = z.x;
            matrix->m[1][2] = z.y;
            matrix->m[2][2] = z.z;
            matrix->t[0] = t.x;
            matrix->t[1] = t.y;
            matrix->t[2] = t.z;
        }
    }
    return ok;
}
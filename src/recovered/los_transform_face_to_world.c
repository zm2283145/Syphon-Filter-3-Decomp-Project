#include "sf3/recovered.h"

/* LosTransformFaceToWorld: SYPHON.MAP name (SF2 counterpart at the same position after LOSSetupGTE, same 548-byte size). Transforms the three face vertices with ApplyMatrixLV plus the matrix translation, in place. */

typedef struct SfLosMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLosMatrix;
typedef struct SfLosVector { int32_t vx, vy, vz, pad; } SfLosVector;
typedef struct SfLosAnimFace {
    uint8_t pad_00[0x18];
    int16_t *vertex_18[3];
} SfLosAnimFace;

#define LOS_TRANSFORM_VERTEX(k) \
    v.vx = face->vertex_18[k][0]; \
    v.vy = face->vertex_18[k][1]; \
    v.vz = face->vertex_18[k][2]; \
    ApplyMatrixLV((const uint8_t *)matrix, (const uint32_t *)&v, (uint32_t *)&v); \
    v.vx += matrix->t[0]; \
    v.vy += matrix->t[1]; \
    v.vz += matrix->t[2]; \
    face->vertex_18[k][0] = v.vx; \
    face->vertex_18[k][1] = v.vy; \
    face->vertex_18[k][2] = v.vz

void LosTransformFaceToWorld(SfLosAnimFace *face, SfLosMatrix *matrix)
{
    SfLosVector v;

    LOS_TRANSFORM_VERTEX(0);
    LOS_TRANSFORM_VERTEX(1);
    LOS_TRANSFORM_VERTEX(2);
}

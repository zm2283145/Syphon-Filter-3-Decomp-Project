#include "sf3/recovered.h"

/* collideTransformBox: name from the SF2 prototype SYPHON.MAP (neighbour after EGSCollideGetUntransformedBox, same 400-byte size and references as SF2 0x8008A3A8); scales the transposed rotation axes by the box extents and transforms the box origin. */

/* Names from the SF2 prototype SYPHON.MAP (same 400-byte size and references as SF2 0x8008A3A8). */
typedef struct SfBoxVector {
    int32_t vx, vy, vz, pad;
} SfBoxVector;

typedef struct SfCollideBox {
    SfBoxVector min;
    SfBoxVector max;
} SfCollideBox;

typedef struct SfCollideMatrix16 {
    int16_t m[3][3];
} SfCollideMatrix16;

typedef struct SfCollideBoxAxes {
    SfBoxVector origin;
    int32_t axis[3][4];
} SfCollideBoxAxes;

extern void EGSGeometry_TransformPoint(SfCollideBox *box, SfCollideMatrix16 *matrix, SfCollideBoxAxes *out);

int32_t collideTransformBox(SfCollideBox *box, SfCollideMatrix16 *matrix, SfCollideBoxAxes *out)
{
    int32_t axis[3][4];

    axis[0][0] = matrix->m[0][0];
    axis[0][1] = matrix->m[1][0];
    axis[0][2] = matrix->m[2][0];
    axis[1][0] = matrix->m[0][1];
    axis[1][1] = matrix->m[1][1];
    axis[1][2] = matrix->m[2][1];
    axis[2][0] = matrix->m[0][2];
    axis[2][1] = matrix->m[1][2];
    axis[2][2] = matrix->m[2][2];
    out->axis[0][0] = EGSMathFIXMul(axis[0][0], box->max.vx - box->min.vx);
    out->axis[0][1] = EGSMathFIXMul(axis[0][1], box->max.vx - box->min.vx);
    out->axis[0][2] = EGSMathFIXMul(axis[0][2], box->max.vx - box->min.vx);
    out->axis[1][0] = EGSMathFIXMul(axis[1][0], box->max.vy - box->min.vy);
    out->axis[1][1] = EGSMathFIXMul(axis[1][1], box->max.vy - box->min.vy);
    out->axis[1][2] = EGSMathFIXMul(axis[1][2], box->max.vy - box->min.vy);
    out->axis[2][0] = EGSMathFIXMul(axis[2][0], box->max.vz - box->min.vz);
    out->axis[2][1] = EGSMathFIXMul(axis[2][1], box->max.vz - box->min.vz);
    out->axis[2][2] = EGSMathFIXMul(axis[2][2], box->max.vz - box->min.vz);
    EGSGeometry_TransformPoint(box, matrix, out);
    return 0;
}
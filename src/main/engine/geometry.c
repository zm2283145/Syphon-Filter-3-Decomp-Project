/* SF3 unit: egs_geometry_int_get_distance_point_to_point | EGSGeometryINT_GetDistancePointToPoint */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_int_get_distance_point_to_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometryINT_GetDistancePointToPoint(int *a, int *b, int *distance)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int delta[4];
    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    EGSMath_VectorModulus(delta, distance);
    return 0;
}

/* SF3 unit: egs_geometry_int_get_xz_distance_point2_point | EGSGeometryINT_GetXZDistancePoint2Point */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_int_get_xzdistance_point2_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometryINT_GetXZDistancePoint2Point(int *a, int *b, int *distance)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int delta[4];
    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    delta[1] = 0;
    EGSMath_VectorModulus(delta, distance);
    return 0;
}

/* SF3 unit: egs_geometry_get_fuzzy_xz_distance_point2_point | EGSGeometry_GetFuzzyXZDistancePoint2Point */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_get_fuzzy_xzdistance_point2_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *left, int *right, int *distance)
{
    int x = left[0] - right[0];
    int z;
    int sum;
    int diff;
    int half;
    int quarter;
    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    *distance = sum;
    return 0;
}

/* SF3 unit: geometry_fuzzy_distance | EGSGeometry_GetFuzzyDistancePoint2Point */
#include "sf3/recovered.h"

int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *left,
                                                const int32_t *right,
                                                int32_t *output)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    *output = x + ((y + z) >> 2);
    return 0;
}

/* SF3 unit: distance_point_plane | EGSGeometry_GetDistancePoint2Plane */
#include "sf3/recovered.h"

uint32_t EGSGeometry_GetDistancePoint2Plane(const uint32_t *point,
                                           const uint32_t *plane,
                                           uint32_t *output)
{
    uint32_t delta[3];
    register uint32_t first __asm__("$16");
    uint32_t second, third;
    delta[0] = point[0] - plane[0];
    delta[1] = point[1] - plane[1];
    delta[2] = point[2] - plane[2];
    first = (uint32_t)EGSMathFIXMul((int32_t)delta[0], (int32_t)plane[4]);
    second = (uint32_t)EGSMathFIXMul((int32_t)delta[1], (int32_t)plane[5]);
    third = (uint32_t)EGSMathFIXMul((int32_t)delta[2], (int32_t)plane[6]);
    /* Keep both earlier products live through the third call. */
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    *output = first;
    return 0;
}

/* SF3 unit: egs_geometry_vector_rotate_yxz | EGSGeometry_VectorReverseRotateYXZ EGSGeometry_VectorRotateYXZ */
/* EGSGeometry_VectorRotateYXZ / EGSGeometry_VectorReverseRotateYXZ: names from the SF2 prototype SYPHON.MAP (SF3
 * 0x80027ECC / 0x80027FD4). Rotate 'v' by the YXZ Euler angles in 'angles' (RotMatrixYXZ, then ApplyMatrixLV, or
 * ApplyTransposeMatrixLV for the reverse rotation); a zero vector is copied unchanged. Return 0. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
typedef struct { int16_t vx, vy, vz, pad; } SfSVector;
typedef struct { int16_t m[3][3]; int32_t t[3]; } SfMatrix;
extern void *memset(void *dst, int c, unsigned int n);
extern SfMatrix *RotMatrixYXZ(SfSVector *r, SfMatrix *m);
extern SfVector *ApplyMatrixLV(SfMatrix *m, SfVector *v, SfVector *out);
extern SfVector *ApplyTransposeMatrixLV(SfMatrix *m, SfVector *v, SfVector *out);

int32_t EGSGeometry_VectorRotateYXZ(SfVector *v, SfVector *angles, SfVector *out)
{
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ(&rot2, mp);
        ApplyMatrixLV(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}
int32_t EGSGeometry_VectorReverseRotateYXZ(SfVector *v, SfVector *angles, SfVector *out)
{
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ(&rot2, mp);
        ApplyTransposeMatrixLV(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}
/* SF3 unit: egs_geometry_int_vector_get_angle_from_xz_plane | EGSGeometryINT_VectorGetAngleFromXZPlane */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern int SquareRoot0(int value);
extern int ratan2(int y, int x);

int EGSGeometryINT_VectorGetAngleFromXZPlane(int *vector, int *angle)
{
    int length[2];
    int *p = length;

    p[0] = SquareRoot0(vector[0] * vector[0] + vector[2] * vector[2]);
    *angle = -ratan2(vector[1], length[0]);
    return 0;
}

/* SF3 unit: geometry_angle_xz_plane | EGSGeometryFIX_VectorGetAngleFromXZPlane */
#include "sf3/recovered.h"

int32_t ratan2(int32_t y, int32_t x);
int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input, int32_t *output);

int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,
                                                  uint32_t *output)
{
    int32_t horizontal;
    EGSMathFIX_VectorGetXZComponent(input, &horizontal);
    *output = 0u - (uint32_t)ratan2((int32_t)input->word[1], horizontal);
    return 0;
}

/* SF3 unit: geometry_angle_xz | EGSGeometry_VectorGetXZAngleFromZAxis */
#include "sf3/recovered.h"

int32_t ratan2(int32_t y, int32_t x);

int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,
                                               uint32_t *output)
{
    *output = (uint32_t)ratan2((int32_t)input->word[0],
                               (int32_t)input->word[2]);
    return 0;
}

/* SF3 unit: egs_geometry_rotation_matrix_to_angle_yxz | EGSGeometry_RotationMatrixToAngleYXZ */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsgeometry_rotation_matrix_to_angle_yxz.c; names from the SF2 SYPHON.MAP. */

int EGSGeometry_RotationMatrixToAngleYXZ(short *m, int *angles)
{
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(int *, int *);
    extern void EGSGeometry_VectorReverseRotateYXZ(int *, int *, int *);
    int x[4];
    int y[4];
    int z[4];
    int r[4];
    x[0] = m[0];
    x[1] = m[3];
    x[2] = m[6];
    y[0] = m[1];
    y[1] = m[4];
    y[2] = m[7];
    z[0] = m[2];
    z[1] = m[5];
    z[2] = m[8];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(z, angles);
    if (!z[0] && !z[2])
        angles[1] = 0;
    else
        angles[1] = ratan2(z[0], z[2]);
    r[0] = angles[0];
    r[1] = angles[1];
    r[2] = 0;
    EGSGeometry_VectorReverseRotateYXZ(x, r, x);
    angles[2] = ratan2(x[1], x[0]);
    return 0;
}

/* SF3 unit: egs_geometry_int_vector_to_angle_yx | EGSGeometryINT_VectorToAngleYX */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_int_vector_to_angle_yx.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles)
{
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(int *, int *);
    angles[1] = ratan2(vector[0], vector[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(vector, angles);
    angles[2] = 0;
    return 0;
}

/* SF3 unit: egs_geometry_angle_to_vector_yx | EGSGeometry_AngleToVectorYX */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_angle_to_vector_yx.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_AngleToVectorYX(int *angles, int *vector)
{
    struct svector { short x, y, z, pad; };
    extern void RotMatrixYXZ(struct svector *, short *);
    short matrix[16];
    struct svector copy;
    struct svector rotation;
    memset(&rotation, 0, 8);
    rotation.x = angles[0];
    rotation.y = angles[1];
    rotation.z = angles[2];
    copy = rotation;
    RotMatrixYXZ(&copy, matrix);
    vector[0] = matrix[2];
    vector[1] = matrix[5];
    vector[2] = matrix[8];
    return 0;
}

/* SF3 unit: egs_geometry_unit_vector_to_rotation_matrix | EGSGeometry_UnitVectorToRotationMatrix */
#include "sf3/recovered.h"

/* EGSGeometry_UnitVectorToRotationMatrix: SYPHON.MAP name. EGSFrameSetOrientation's matrix build for an
 * already-unit vector, written straight into the caller's matrix (third column the vector, first the horizontal
 * perpendicular (z, 0, -x) or +Z when vertical, second their cross product, optional roll about Z). SF3 returns
 * the identity rotation (gEGSIdentityMatrix) for a null or zero vector. Always returns 1. */
typedef struct { int32_t vx, vy, vz, pad; } SfUnitVec;
typedef struct { int16_t vx, vy, vz, pad; } SfUnitAngles;
typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfUnitMatrix;
extern void *RotMatrixYXZ(SfUnitAngles *r, SfUnitMatrix *m);
extern void OuterProduct12(void *a, void *b, void *c);
extern void *MulMatrix0(void *a, void *b, void *c);

static inline void sfUnitRotYXZ(SfUnitVec *a, SfUnitMatrix *m)
{
    SfUnitAngles rot;

    rot = (SfUnitAngles){ a->vx, a->vy, a->vz };
    RotMatrixYXZ(&rot, m);
}

int32_t EGSGeometry_UnitVectorToRotationMatrix(SfUnitVec *unit, int32_t roll, SfUnitMatrix *matrix)
{
    extern SfUnitMatrix gEGSIdentityMatrix;
    SfUnitVec up;
    SfUnitVec side;
    SfUnitVec dir;
    SfUnitMatrix rotation;
    SfUnitVec angles;

    if (unit == 0 || (unit->vx == 0 && unit->vy == 0 && unit->vz == 0) == 1) {
        matrix->rotation[0] = gEGSIdentityMatrix.rotation[0];
        matrix->rotation[1] = gEGSIdentityMatrix.rotation[1];
        matrix->rotation[2] = gEGSIdentityMatrix.rotation[2];
        matrix->rotation[3] = gEGSIdentityMatrix.rotation[3];
        matrix->rotation[4] = gEGSIdentityMatrix.rotation[4];
        matrix->rotation[5] = gEGSIdentityMatrix.rotation[5];
        matrix->rotation[6] = gEGSIdentityMatrix.rotation[6];
        matrix->rotation[7] = gEGSIdentityMatrix.rotation[7];
        matrix->rotation[8] = gEGSIdentityMatrix.rotation[8];
        return 1;
    }
    dir = *unit;
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t *)&up, (uint32_t *)&up);
    OuterProduct12(&dir, &up, &side);
    matrix->rotation[0] = up.vx;
    matrix->rotation[3] = up.vy;
    matrix->rotation[6] = up.vz;
    matrix->rotation[1] = side.vx;
    matrix->rotation[4] = side.vy;
    matrix->rotation[7] = side.vz;
    matrix->rotation[2] = dir.vx;
    matrix->rotation[5] = dir.vy;
    matrix->rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfUnitRotYXZ(&angles, &rotation);
        MulMatrix0(matrix, &rotation, matrix);
    }
    return 1;
}

/* SF3 unit: egs_geometry_vector_to_rotation_matrix | EGSGeometry_VectorToRotationMatrix */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_vector_to_rotation_matrix.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_VectorToRotationMatrix(const uint32_t *vector, int *matrix, int flags)
{
    extern void EGSGeometry_UnitVectorToRotationMatrix(uint32_t *, int *, int);
    uint32_t unit[4];
    GTEMath_VectorNormal(vector, unit);
    EGSGeometry_UnitVectorToRotationMatrix(unit, matrix, flags);
    return 1;
}

/* SF3 unit: egs_geometry_point_project_on_plane | EGSGeometry_PointProjectOnPlane */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_point_project_on_plane.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_PointProjectOnPlane(uint32_t *point, uint32_t *plane, int *out)
{
    int v[3];
    int dist;
    int *p = v;
    EGSGeometry_GetDistancePoint2Plane(point, plane, (void *)&dist);
    p[0] = EGSMathFIXMul(plane[4], dist);
    p[1] = EGSMathFIXMul(plane[5], dist);
    p[2] = EGSMathFIXMul(plane[6], dist);
    out[0] = point[0] - v[0];
    out[1] = point[1] - v[1];
    out[2] = point[2] - v[2];
    return 0;
}

/* SF3 unit: vector_project_plane | EGSGeometry_VectorProjectOnPlane */
#include "sf3/recovered.h"

uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first __asm__("$16");
    register int32_t axis __asm__("$4");
    register uint32_t coefficient __asm__("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    __asm__("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first;
    __asm__ volatile ("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = coefficient;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    __asm__ volatile ("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)dot);
    __asm__ volatile ("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)dot);
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

/* SF3 unit: egs_geometry_vector_align_along_plane | EGSGeometry_VectorAlignAlongPlane */
#include "sf3/recovered.h"

extern int32_t EGSMath_VectorModulus(int32_t *vector, int32_t *length);

static inline void scalePlaneNormal(int32_t factor, int32_t *dot,
                                    const int32_t *normal, int32_t *scaled)
{
    int32_t x = normal[0];

    *dot = factor;
    scaled[0] = EGSMathFIXMul(x, factor);
    scaled[1] = EGSMathFIXMul(normal[1], *dot);
    scaled[2] = EGSMathFIXMul(normal[2], *dot);
}

/* Project onto the plane and restore the input length. The zero projection
 * has no direction, so return 1 and leave a zero vector in output. */
int32_t EGSGeometry_VectorAlignAlongPlane(int32_t *vector, const int32_t *normal,
                                         int32_t *output)
{
    int32_t direction[4];
    int32_t scaled[4];
    int32_t dot;
    int32_t length;
    int32_t factor = EGSMathFIXMul(vector[0], normal[0])
                   + EGSMathFIXMul(vector[1], normal[1])
                   + EGSMathFIXMul(vector[2], normal[2]);

    scalePlaneNormal(factor, &dot, normal, scaled);
    direction[0] = vector[0] - scaled[0];
    direction[1] = vector[1] - scaled[1];
    direction[2] = vector[2] - scaled[2];

    if (direction[0] == 0 && direction[1] == 0 && direction[2] == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        return 1;
    }

    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
    EGSMath_VectorModulus(vector, &length);
    output[0] = EGSMathFIXMul(direction[0], length);
    output[1] = EGSMathFIXMul(direction[1], length);
    output[2] = EGSMathFIXMul(direction[2], length);
    return 0;
}

/* SF3 unit: egs_geometry_int_point_project_on_plane_along_y | iEGSGeometryINT_PointProjectOnPlaneAlongY */
#include "sf3/recovered.h"

int32_t iEGSGeometryINT_PointProjectOnPlaneAlongY(int32_t *point, int32_t *origin, int32_t *e1, int32_t *e2, int32_t *y)
{
    int32_t v[3];
    int32_t e2x = e2[0];
    int32_t e1z = e1[2];
    int32_t dx = point[0] - origin[0];
    int32_t dz = point[2] - origin[2];
    int32_t e1x = e1[0];
    int32_t e2z = e2[2];

    v[2] = e2x * e1z - e2z * e1x;
    v[0] = dz * e2x - dx * e2z;
    v[1] = dx * e1z - dz * e1x;
    if (v[2] != 0) {
        *y = origin[1] + (v[0] * e1[1] + v[1] * e2[1]) / v[2];
        return 1;
    }
    return 0;
}
/* SF3 unit: i_egsgeometry_fix_point_project_on_plane_along_y | iEGSGeometryFIX_PointProjectOnPlaneAlongY */
#include "sf3/recovered.h"

int32_t iEGSGeometryFIX_PointProjectOnPlaneAlongY(int32_t *point, int32_t *origin, int32_t *e1, int32_t *e2, int32_t *y)
{
    int32_t v[3];
    int32_t e2x = e2[0];
    int32_t e1z = e1[2];
    int32_t dx = point[0] - origin[0];
    int32_t dz = point[2] - origin[2];
    int32_t e1x = e1[0];
    int32_t e2z = e2[2];

    v[2] = EGSMathFIXMul(e2x, e1z) - EGSMathFIXMul(e2z, e1x);
    v[0] = EGSMathFIXMul(dz, e2x) - EGSMathFIXMul(dx, e2z);
    v[1] = EGSMathFIXMul(dx, e1z) - EGSMathFIXMul(dz, e1x);
    if (v[2] != 0) {
        *y = origin[1] + EGSMathFIXDiv(EGSMathFIXMul(v[0], e1[1]) + EGSMathFIXMul(v[1], e2[1]), v[2]);
        return 1;
    }
    return 0;
}
/* SF3 unit: egs_geometry_int_point_project_on_face_plane_along_y | EGSGeometryINT_PointProjectOnFacePlaneAlongY */
/* Names from the SF2 prototype SYPHON.MAP; EGSFace layout and parameter names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int32_t flags; VECTOR v[3]; } EGSFace; /* layout guess: three 16-byte vertices at +4 */

extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);

uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(VECTOR *point, EGSFace *face, VECTOR *out)
{
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;

    origin = face->v[1];
    e1.vx = face->v[2].vx - origin.vx;
    e1.vy = face->v[2].vy - origin.vy;
    e1.vz = face->v[2].vz - origin.vz;
    e2.vx = face->v[0].vx - origin.vx;
    e2.vy = face->v[0].vy - origin.vy;
    e2.vz = face->v[0].vz - origin.vz;
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(point, &origin, &e1, &e2, out);
}


/* SF3 unit: egs_geometry_int_point_project_on_face_plane_along_z | EGSGeometryINT_PointProjectOnFacePlaneAlongZ */
/* Names from the SF2 prototype SYPHON.MAP; EGSFace layout and parameter names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int32_t flags; VECTOR v[3]; } EGSFace; /* layout guess: three 16-byte vertices at +4 */

extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);

uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(VECTOR *point, EGSFace *face, VECTOR *out)
{
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR p;
    int32_t t;

    origin = face->v[1];
    e1.vx = face->v[2].vx - origin.vx;
    e1.vy = face->v[2].vy - origin.vy;
    e1.vz = face->v[2].vz - origin.vz;
    e2.vx = face->v[0].vx - origin.vx;
    e2.vy = face->v[0].vy - origin.vy;
    e2.vz = face->v[0].vz - origin.vz;
    p.vx = point->vy;
    p.vy = point->vz;
    p.vz = point->vx;
    t = origin.vx; origin.vx = origin.vy; origin.vy = origin.vz; origin.vz = t;
    t = e1.vx; e1.vx = e1.vy; e1.vy = e1.vz; e1.vz = t;
    t = e2.vx; e2.vx = e2.vy; e2.vy = e2.vz; e2.vz = t;
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(&p, &origin, &e1, &e2, out);
}



/* SF3 unit: egs_geometry_point_project_on_plane_along_y | EGSGeometryFIX_PointProjectOnPlaneAlongY EGSGeometryINT_PointProjectOnPlaneAlongY */
/* EGSGeometryINT_PointProjectOnPlaneAlongY: SF2 SYPHON.MAP name by position (follows
 * EGSGeometryINT_PointProjectOnFacePlaneAlongZ; 320 bytes in both games). Builds two in-plane edge vectors from the
 * plane normal's dominant axis and projects point onto the plane (origin, normal) with
 * iEGSGeometryINT_PointProjectOnPlaneAlongY (abs via __builtin_abs reproduces the in-place negate). EGSPlane layout and parameter names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { VECTOR origin; VECTOR normal; } EGSPlane; /* layout guess */

extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
extern uint8_t iEGSGeometryFIX_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);

uint8_t EGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, EGSPlane *plane, VECTOR *out)
{
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR normal;
    int32_t vx, vy, vz;
    int32_t ax, ay, az, m, t;

    origin = plane->origin;
    normal = plane->normal;
    vy = normal.vy;
    vx = normal.vx;
    vz = normal.vz;
    ay = __builtin_abs(vy);
    ax = __builtin_abs(vx);
    az = __builtin_abs(vz);
    t = ay;
    if (ay < az)
        t = az;
    m = ax;
    if (m < t)
        m = t;
    if (m == ax) {
        e1.vx = -vy;
        e1.vy = vx;
        e1.vz = 0;
        e2.vx = -vz;
        e2.vy = 0;
        e2.vz = vx;
    } else if (m == ay) {
        e1.vx = 0;
        e1.vy = -vz;
        e1.vz = vy;
        e2.vx = vy;
        e2.vy = -vx;
        e2.vz = 0;
    } else {
        e1.vx = vz;
        e1.vy = 0;
        e1.vz = -vx;
        e2.vx = 0;
        e2.vy = vz;
        e2.vz = -vy;
    }
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(point, &origin, &e1, &e2, out);
}
/* EGSGeometryFIX_PointProjectOnPlaneAlongY: SF2 SYPHON.MAP name by position (follows the INT version; same 320-byte
 * body calling the fixed-point projection iEGSGeometryFIX_PointProjectOnPlaneAlongY). */
uint8_t EGSGeometryFIX_PointProjectOnPlaneAlongY(VECTOR *point, EGSPlane *plane, VECTOR *out)
{
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR normal;
    int32_t vx, vy, vz;
    int32_t ax, ay, az, m, t;

    origin = plane->origin;
    normal = plane->normal;
    vy = normal.vy;
    vx = normal.vx;
    vz = normal.vz;
    ay = __builtin_abs(vy);
    ax = __builtin_abs(vx);
    az = __builtin_abs(vz);
    t = ay;
    if (ay < az)
        t = az;
    m = ax;
    if (m < t)
        m = t;
    if (m == ax) {
        e1.vx = -vy;
        e1.vy = vx;
        e1.vz = 0;
        e2.vx = -vz;
        e2.vy = 0;
        e2.vz = vx;
    } else if (m == ay) {
        e1.vx = 0;
        e1.vy = -vz;
        e1.vz = vy;
        e2.vx = vy;
        e2.vy = -vx;
        e2.vz = 0;
    } else {
        e1.vx = vz;
        e1.vy = 0;
        e1.vz = -vx;
        e2.vx = 0;
        e2.vy = vz;
        e2.vz = -vy;
    }
    return iEGSGeometryFIX_PointProjectOnPlaneAlongY(point, &origin, &e1, &e2, out);
}
/* SF3 unit: egs_geometry_transform_point | EGSGeometry_TransformPoint */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_transform_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_TransformPoint(const uint32_t *point, const uint8_t *matrix, uint32_t *output)
{
    ApplyMatrixLV(matrix, point, output);
    output[0] += *(uint32_t *)(matrix + 20);
    output[1] += *(uint32_t *)(matrix + 24);
    output[2] += *(uint32_t *)(matrix + 28);
    return 0;
}

/* SF3 unit: geometry_reverse_transform_point | EGSGeometry_ReverseTransformPoint */
#include "sf3/recovered.h"

extern void sf3_reverse_transform_point(void *point);

int32_t EGSGeometry_ReverseTransformPoint(void *point)
{
    sf3_reverse_transform_point(point);
    return 0;
}

/* SF3 unit: geometry_reverse_transform_vector | EGSGeometry_ReverseTransformVector */
#include "sf3/recovered.h"

SfOffset4 *ApplyTransposeMatrixLV(uint32_t *matrix, SfOffset4 *input,
                                  SfOffset4 *output);

int32_t EGSGeometry_ReverseTransformVector(SfOffset4 *input,
                                            uint32_t *matrix,
                                            SfOffset4 *output)
{
    ApplyTransposeMatrixLV(matrix, input, output);
    return 0;
}

/* SF3 unit: egs_geometry_get_bounding_box | EGSGeometry_GetBoundingBox */
#include "sf3/recovered.h"

int EGSGeometry_GetBoundingBox(int32_t *points, int count, int32_t *box)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    Vec mn;
    Vec mx;
    Vec *p;
    int i;
    int t;

    if (points == 0 || count <= 0 || box == 0) {
        return 1;
    }
    mn = *(Vec *)points;
    mx = *(Vec *)points;
    for (i = 1; i < count; i++) {
        p = (Vec *)points + i;
        t = p->x; if (mn.x < t) t = mn.x; mn.x = t;
        t = p->y; if (mn.y < t) t = mn.y; mn.y = t;
        t = p->z; if (mn.z < t) t = mn.z; mn.z = t;
        t = p->x; if (t < mx.x) t = mx.x; mx.x = t;
        t = p->y; if (t < mx.y) t = mx.y; mx.y = t;
        t = p->z; if (t < mx.z) t = mx.z; mx.z = t;
    }
    ((Vec *)box)[0] = mn;
    ((Vec *)box)[1] = mx;
    return 0;
}

/* SF3 unit: egs_geometry_get_box_points | EGSGeometry_GetBoxPoints */
#include "sf3/recovered.h"

/* EGSGeometry_GetBoxPoints: SYPHON.MAP name. Expands an axis-aligned box (min at +0, max at +16, 4-word vectors)
 * into its 8 corner points (SVECTORs): corner 0 is the min point (transformed by 'matrix' when given), the edge
 * vectors are the columns of the matrix scaled by the box extent (ScaleMatrix) or of a diagonal identity copy, and
 * corner i adds column 0/1/2 to corner i-1 for bits 0/1/2 of i. Returns 1 for a null box or output, else 0. */
typedef struct { int16_t vx, vy, vz, pad; } SfBoxPoint;
typedef struct { int32_t vx, vy, vz, pad; } SfBoxVec;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfBoxMatrix;
extern void *ApplyMatrixSV(SfBoxMatrix *m, SfBoxPoint *in, SfBoxPoint *out);
extern void *ScaleMatrix(SfBoxMatrix *m, SfBoxVec *v);

int32_t EGSGeometry_GetBoxPoints(int32_t *box, SfBoxPoint *points, SfBoxMatrix *matrix)
{
    extern SfBoxMatrix gEGSIdentityMatrix;
    SfBoxVec size;
    SfBoxMatrix m;
    SfBoxVec col;
    SfBoxPoint *p;
    int i;

    if (box == 0 || points == 0)
        return 1;
    points[0].vx = box[0];
    points[0].vy = box[1];
    points[0].vz = box[2];
    if (matrix != 0) {
        ApplyMatrixSV(matrix, points, points);
        points[0].vx += matrix->t[0];
        points[0].vy += matrix->t[1];
        points[0].vz += matrix->t[2];
        size.vx = box[4] - box[0];
        size.vy = box[5] - box[1];
        size.vz = box[6] - box[2];
        m = *matrix;
        ScaleMatrix(&m, &size);
    } else {
        m = gEGSIdentityMatrix;
        size.vx = box[4] - box[0];
        size.vy = box[5] - box[1];
        size.vz = box[6] - box[2];
        m.m[0][0] = size.vx;
        m.m[1][1] = size.vy;
        m.m[2][2] = size.vz;
    }
    for (i = 1; i < 8; i++) {
        p = &points[i];
        *p = *points;
        if (i & 1) {
            col.vx = m.m[0][0];
            col.vy = m.m[1][0];
            col.vz = m.m[2][0];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 2) {
            col.vx = m.m[0][1];
            col.vy = m.m[1][1];
            col.vz = m.m[2][1];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 4) {
            col.vx = m.m[0][2];
            col.vy = m.m[1][2];
            col.vz = m.m[2][2];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
    }
    return 0;
}

/* SF3 unit: egs_quat_from_yxz | EGSQuatFromYXZ */
#include "sf3/recovered.h"

/* EGSQuatFromYXZ: SF2 SYPHON.MAP name by position (544 bytes in both games). Builds a quaternion (12-bit fixed
 * point, q[0..3]) from Y/X/Z Euler angles (ang[0..2], 4096 = full turn) using the half-angle sines and cosines. */
void EGSQuatFromYXZ(int32_t *ang, int32_t *q)
{
    int32_t h0, h1, h2;
    int32_t c0, c1, c2;
    int32_t s0, s1, s2;
    int32_t t1, t2, t3, t4;

    h0 = ang[0] / 2;
    h1 = ang[1] / 2;
    h2 = ang[2] / 2;
    c0 = rcos(h0);
    c1 = rcos(h1);
    c2 = rcos(h2);
    s0 = rsin(h0);
    s1 = rsin(h1);
    s2 = rsin(h2);
    t1 = c1 * c2;
    t2 = s1 * s2;
    t3 = s1 * c2;
    t4 = c1 * s2;
    t1 /= 4096;
    t2 /= 4096;
    t3 /= 4096;
    t4 /= 4096;
    q[0] = c0 * t1 + s0 * t2;
    q[1] = s0 * t1 + c0 * t2;
    q[2] = c0 * t3 - s0 * t4;
    q[3] = c0 * t4 - s0 * t3;
    q[0] /= 4096;
    q[1] /= 4096;
    q[2] /= 4096;
    q[3] /= 4096;
}
/* SF3 unit: egs_quat_from_angle_axis | EGSQuatFromAngleAxis */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsquat_from_angle_axis.c; names from the SF2 SYPHON.MAP. */

void EGSQuatFromAngleAxis(int *angle_axis, int *quat)
{
    int half = angle_axis[0] / 2;
    int c = rcos(half);
    int s = rsin(half);
    quat[0] = c;
    quat[1] = s * angle_axis[1] / 4096;
    quat[2] = s * angle_axis[2] / 4096;
    quat[3] = s * angle_axis[3] / 4096;
}

/* SF3 unit: egs_quat_to_matrix_rot | EGSQuatToMatrixRot */
#include "sf3/recovered.h"

void EGSQuatToMatrixRot(int32_t *q, int16_t *m)
{
    int32_t x2 = q[1] * 2;
    int32_t y2 = q[2] * 2;
    int32_t z2 = q[3] * 2;
    int32_t xx = q[1] * x2;
    int32_t xy = q[1] * y2;
    int32_t xz = q[1] * z2;
    int32_t yy = q[2] * y2;
    int32_t yz = q[2] * z2;
    int32_t zz = q[3] * z2;
    int32_t wx = q[0] * x2;
    int32_t wy = q[0] * y2;
    int32_t wz = q[0] * z2;

    m[0] = 4096 - (yy + zz) / 4096;
    m[1] = (xy - wz) / 4096;
    m[2] = (xz + wy) / 4096;
    m[3] = (xy + wz) / 4096;
    m[4] = 4096 - (xx + zz) / 4096;
    m[5] = (yz - wx) / 4096;
    m[6] = (xz - wy) / 4096;
    m[7] = (yz + wx) / 4096;
    m[8] = 4096 - (xx + yy) / 4096;
}

/* SF3 unit: egs_quat_slerp_info_reset_start_and_end | EGSQuatSlerpInfoResetStartAndEnd */
#include "sf3/recovered.h"

/* EGSQuatSlerpInfoResetStartAndEnd: SYPHON.MAP name. Loads a new start/end quaternion pair into a slerp record
 * (q0 +0, q1 +16, angle +32, sin(angle) +36, flags +40, reference quaternion +44; 12-bit fixed point). The end is
 * negated to take the short way round - by the sign of q0.q1, or, when flag bit 1 is set, when q0 and q1 lie on
 * opposite sides of the reference quaternion. Flag bit 0 (true slerp) is set when the angle is not tiny
 * (dot < 4056) and its sine is non-zero. */
typedef struct { int32_t v[4]; } SfQuat;
typedef struct { SfQuat q0; SfQuat q1; int32_t ang; int32_t sn; int32_t flags; SfQuat ref; int32_t t; } SfSlerpInfo;
extern int32_t EGSMathArccos(int32_t c);

void EGSQuatSlerpInfoResetStartAndEnd(SfSlerpInfo *r, SfQuat *q0, SfQuat *q1)
{
    int32_t dot;
    int32_t d0;
    int32_t d1;
    uint8_t neg = 0;

    r->q0 = *q0;
    r->q1 = *q1;
    dot = (q0->v[0] * q1->v[0] + q0->v[1] * q1->v[1] + q0->v[2] * q1->v[2] + q0->v[3] * q1->v[3]) / 4096;
    if (r->flags & 2) {
        d0 = (q0->v[0] * r->ref.v[0] + q0->v[1] * r->ref.v[1] + q0->v[2] * r->ref.v[2] + q0->v[3] * r->ref.v[3]) / 4096;
        d1 = (q1->v[0] * r->ref.v[0] + q1->v[1] * r->ref.v[1] + q1->v[2] * r->ref.v[2] + q1->v[3] * r->ref.v[3]) / 4096;
        if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0))
            neg = 1;
    } else if (dot < 0) {
        neg = 1;
    }
    if (neg) {
        dot = -dot;
        r->q1.v[0] = -r->q1.v[0];
        r->q1.v[1] = -r->q1.v[1];
        r->q1.v[2] = -r->q1.v[2];
        r->q1.v[3] = -r->q1.v[3];
    }
    if (dot < 4056) {
        r->ang = EGSMathArccos(dot);
        r->sn = rsin(r->ang);
        if (r->sn != 0) {
            r->flags |= 1;
            return;
        }
    }
    r->flags &= ~1;
}

/* SF3 unit: egs_quat_slerp | EGSQuatSlerp */
#include "sf3/recovered.h"

/* EGSQuatSlerp: SF2 SYPHON.MAP name by position (516 bytes in both games). Interpolates between the two quaternions
 * of a slerp record (q0 at +0, q1 at +16, angle +32, sin(angle) +36, flags +40, t +60; 12-bit fixed point): a true
 * slerp when flag bit 0 is set, otherwise a linear blend. Writes the result to 'out'. */
typedef struct { int32_t q0[4]; int32_t q1[4]; int32_t ang; int32_t sn; int32_t flags; int32_t pad[4]; int32_t t; } SlerpRec;
void EGSQuatSlerp(SlerpRec *r, int32_t *out)
{
    int32_t *s = r->q0;
    int32_t *q1 = r->q1;
    int32_t ang = r->ang;
    int32_t sn = r->sn;
    int32_t t = r->t;
    int32_t a;
    int32_t b;

    if (r->flags & 1) {
        a = (rsin((4096 - t) * ang / 4096) << 12) / sn;
        b = (rsin(t * ang / 4096) << 12) / sn;
    } else {
        a = 4096 - t;
        b = t;
    }
    out[0] = (a * s[0] + b * q1[0]) / 4096;
    out[1] = (a * s[1] + b * q1[1]) / 4096;
    out[2] = (a * s[2] + b * q1[2]) / 4096;
    out[3] = (a * s[3] + b * q1[3]) / 4096;
}
/* SF3 unit: math_arccos | EGSMathArccos */
#include "sf3/recovered.h"

extern int32_t SquareRoot12(int32_t value);
extern int32_t ratan2(int32_t first, int32_t second);

int32_t EGSMathArccos(int32_t value)
{
    int32_t square = (int32_t)SF_LINEAR_PRODUCT(value, value);
    return ratan2(SquareRoot12(0x1000 - square / 0x1000), value);
}


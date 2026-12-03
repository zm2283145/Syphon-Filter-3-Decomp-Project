#include "sf3/recovered.h"

/* LOSGeometry_GetIntersectLine2AnimFacePlane: name from the SF2 prototype SYPHON.MAP (same position and size, 636 bytes). Transforms an animated face into LOS-line space (losMatrix.308/inverseLosMatrix.309 are function statics in the SF2 MAP; here externs losMatrix308/inverseLosMatrix309), intersects it with iLOSGeometry_GetIntersectXYPoint2Face and maps the hit back to world space. SDK callees named from the SF2 MAP LIBGTE order (RotTrans, SetTransMatrix, ApplyRotMatrix, SetRotMatrix). losZeroVector (rodata 0x8010D7F0) is a guessed name. Struct layouts are guesses. */

typedef struct SfLgSVec { int16_t x, y, z, pad; } SfLgSVec;
typedef struct SfLgVec { int32_t x, y, z, pad; } SfLgVec;
typedef struct SfLgAnimFace {
    uint8_t pad_00[8];
    SfLgSVec *normal;
    uint8_t pad_0c[8];
    int32_t count;
    SfLgSVec *verts[4];
} SfLgAnimFace;
typedef struct SfLgLine {
    SfLgVec pos;
    SfLgVec dir;
} SfLgLine;
typedef struct SfLgPoly {
    int32_t count;
    SfLgVec pts[4];
    SfLgVec normal;
} SfLgPoly;

extern const SfLgVec losZeroVector;
extern SfMatrixView32 losMatrix308;
extern SfMatrixView32 inverseLosMatrix309;
extern void AnimFaceCalculateUnitNormal(SfLgAnimFace *face);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void EGSGeometry_UnitVectorToRotationMatrix(SfLgVec *dir, int32_t roll, SfMatrixView32 *m);
extern void SetRotMatrix(SfMatrixView32 *m);
extern void SetTransMatrix(SfMatrixView32 *m);
extern void RotTrans(SfLgSVec *v, SfLgVec *out, int32_t *flag);
extern void ApplyRotMatrix(SfLgSVec *v, SfLgVec *out);
extern uint8_t iLOSGeometry_GetIntersectXYPoint2Face(const SfLgVec *point, SfLgPoly *poly, int32_t flags, SfLgVec *out);

int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(SfLgLine *line, SfLgAnimFace *face, SfLgVec *out, SfLgVec *normal)
{
    SfLgPoly poly;
    SfLgVec origin;
    SfLgVec dir;
    int32_t flag;
    int32_t count = face->count;
    int32_t i;
    SfLgSVec *n;
    uint8_t hit;

    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    n = face->normal;
    AnimFaceCalculateUnitNormal(face);
    normal->x = n->x;
    normal->y = n->y;
    normal->z = n->z;
    origin = losZeroVector;
    poly.count = count;
    PushMatrix();
    GTEMath_VectorNormal((const uint32_t *)&line->dir, (uint32_t *)&dir);
    EGSGeometry_UnitVectorToRotationMatrix(&dir, 0, &losMatrix308);
    losMatrix308.translation[0] = line->pos.x;
    losMatrix308.translation[1] = line->pos.y;
    losMatrix308.translation[2] = line->pos.z;
    EGSMath_MatrixInvert(&losMatrix308, &inverseLosMatrix309);
    SetRotMatrix(&inverseLosMatrix309);
    SetTransMatrix(&inverseLosMatrix309);
    for (i = 0; i < count; i++) {
        RotTrans(face->verts[i], &poly.pts[i], &flag);
    }
    ApplyRotMatrix(face->normal, &poly.normal);
    hit = iLOSGeometry_GetIntersectXYPoint2Face(&origin, &poly, 0x2140, out);
    if (hit) {
        ApplyMatrixLV((const uint8_t *)&losMatrix308, (const uint32_t *)out, (uint32_t *)out);
        out->x += losMatrix308.translation[0];
        out->y += losMatrix308.translation[1];
        out->z += losMatrix308.translation[2];
    }
    PopMatrix();
    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    face->normal->y = -face->normal->y;
    return hit == 0;
}

#include "sf3/recovered.h"

/* iLOSSetupAnimFace: name is a GUESS (SF3 routine between TransformGobjFaceToWorld and GTELOSFinish; no SF2 counterpart of this size). Fills a 3- or 4-vertex animated face (count from the sign of the poly header word) with pointers into the vertex array using the poly's vertex indices. */

typedef struct SfLosPolySrc {
    uint8_t *poly_00;
    uint32_t *verts_04;
} SfLosPolySrc;
typedef struct SfLosAnimFaceOut {
    uint8_t pad_00[0x14];
    int32_t count_14;
    uint32_t *vertex_18[4];
} SfLosAnimFaceOut;

void iLOSSetupAnimFace(SfLosPolySrc *src, SfLosAnimFaceOut *face)
{
    uint8_t *poly = src->poly_00;
    int32_t count = 3;

    if (*(int32_t *)poly < 0)
        count = 4;
    face->count_14 = count;
    if (count == 3) {
        face->vertex_18[0] = &src->verts_04[poly[7]];
        face->vertex_18[1] = &src->verts_04[poly[10]];
        face->vertex_18[2] = &src->verts_04[poly[11]];
    } else if (count == 4) {
        face->vertex_18[0] = &src->verts_04[poly[7]];
        face->vertex_18[1] = &src->verts_04[poly[10]];
        face->vertex_18[2] = &src->verts_04[poly[8]];
        face->vertex_18[3] = &src->verts_04[poly[11]];
    }
}

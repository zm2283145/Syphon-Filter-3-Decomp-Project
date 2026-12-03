#include "sf3/recovered.h"

/* TransformGobjFaceToWorld: SYPHON.MAP name (SF2 counterpart at the same position before GTELOSFinish, same 204-byte size, single call to ApplyMatrixSV). */

typedef struct SfTgMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTgMatrix;
typedef struct SfTgFace {
    uint8_t pad_00[0x14];
    int32_t count_14;
    int16_t *vertex_18[4];
} SfTgFace;

void TransformGobjFaceToWorld(SfTgFace *src, SfTgMatrix *matrix, SfTgFace *dst)
{
    extern int16_t *ApplyMatrixSV(SfTgMatrix *m, int16_t *in, int16_t *out);
    int32_t i;

    for (i = 0; i < src->count_14; i++) {
        ApplyMatrixSV(matrix, src->vertex_18[i], dst->vertex_18[i]);
        dst->vertex_18[i][0] += matrix->t[0];
        dst->vertex_18[i][1] += matrix->t[1];
        dst->vertex_18[i][2] += matrix->t[2];
    }
}

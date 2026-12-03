#include "sf3/recovered.h"

int32_t EGSCollideGetUntransformedBox(SfAddress anim, int32_t *box);
void collideTransformBox(int32_t *box, void *matrix, void *output);

int32_t EGSCollideGetTransformedBox(SfAddress gobj, uint32_t unused, void *output)
{
    int32_t box[8];
    uint32_t matrix[8];
    SfAddress frame = *(SfAddress *)(uintptr_t)(gobj + 0xcu);

    EGSCollideGetUntransformedBox(gobj, box);
    EGSFrameGetMatrix((const SfFrame *)(uintptr_t)frame, NULL, (SfMatrixView32 *)matrix);
    collideTransformBox(box, matrix, output);
    return 0;
}


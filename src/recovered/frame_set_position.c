#include "sf3/recovered.h"

int32_t EGSFrameSetPosition(SfFrame *frame, const SfFrame *relative,
                            const uint32_t *position)
{
    int32_t result;

    if (frame->node != 0) {
        SfVectorWords12 local;

        result = EGSFrameTransformPoint(position, relative,
            (const SfFrame *)(uintptr_t)
                ((const SfFrameNode *)(uintptr_t)frame->node)->parent,
            local.word);
        local.word[1] = 0u - local.word[1];
        ((SfMatrixView32 *)(uintptr_t)frame->node)->translation[0] = local.word[0];
        ((SfMatrixView32 *)(uintptr_t)frame->node)->translation[1] = local.word[1];
        ((SfMatrixView32 *)(uintptr_t)frame->node)->translation[2] = local.word[2];
        ((uint8_t *)(uintptr_t)frame->node)[0x2c] = 1;
    } else {
        SfVectorWords12 local;

        result = EGSFrameTransformPoint(position, relative, 0, local.word);
        local.word[1] = 0u - local.word[1];
        ((SfMatrixView32 *)frame)->translation[0] = local.word[0];
        ((SfMatrixView32 *)frame)->translation[1] = local.word[1];
        ((SfMatrixView32 *)frame)->translation[2] = local.word[2];
    }
    return result;
}

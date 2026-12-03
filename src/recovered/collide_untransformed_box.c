#include "sf3/recovered.h"

int32_t EGSCollideGetUntransformedBox(SfAddress anim, int32_t *box)
{
    int32_t result = EGSAnimGetBox((const SfAnim *)(uintptr_t)anim, 0, (SfBounds *)box);
    int32_t y;

    if (result != 0) {
        return result;
    }
    y = box[1];
    box[1] = -box[5];
    box[5] = -y;
    return 0;
}

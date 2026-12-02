#include "sf3/recovered.h"

int32_t EGSDisplayDeletePoly(SfAddress display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(uintptr_t)(display + 0x98),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

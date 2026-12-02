#include "sf3/recovered.h"

int32_t EGSDisplayDeleteChar(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x94),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

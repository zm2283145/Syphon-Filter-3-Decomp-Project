#include "sf3/recovered.h"

int32_t EGSDisplayDeleteSprite(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)(object + 0x28);
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x90),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)(object + 0x28) = 0;
        }
    }
    return 0;
}

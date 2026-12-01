#include "sf3/recovered.h"

int32_t EGSDisplayHAStop(uint8_t *owner, int32_t selector)
{
    uint32_t callback, flags;
    uint8_t *payload = (uint8_t *)(uintptr_t)EGSDisplayGetHA(owner, selector);

    if (!payload)
        return 45;
    if (*(const int32_t *)(payload + 32) < 0) {
        callback = *(const uint32_t *)(payload + 28);
        if (callback)
            ((void (*)(uint8_t *, uint32_t, uint32_t))(uintptr_t)callback)(
                owner, 0x80000000u, *(const uint32_t *)(payload + 36));
    }
    EGSListRemove((SfAddress *)(owner + 32),
                  (SfListNode *)(uintptr_t)*(const SfAddress *)payload);
    *(int16_t *)(payload + 4) = -1;
    flags = *(const uint32_t *)(payload + 8);
    *(SfAddress *)payload = 0;
    *(uint32_t *)(payload + 44) = 0xffffffffu;
    *(uint32_t *)(payload + 8) = flags & 0xafffffffu;
    return 0;
}

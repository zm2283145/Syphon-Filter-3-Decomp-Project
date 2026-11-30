#include "sf3/recovered.h"

uint32_t EGSDisplayGetHAWithType(const uint8_t *owner, int32_t type)
{
    uint32_t node = *(const uint32_t *)(owner + 32);
    while (node) {
        uint32_t payload = *(const uint32_t *)(uintptr_t)node;
        if (type < 0 || *(const uint32_t *)(uintptr_t)(payload + 40) == (uint32_t)type)
            return payload;
        node = *(const uint32_t *)(uintptr_t)(node + 8);
    }
    return 0;
}

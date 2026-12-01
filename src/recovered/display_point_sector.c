#include "sf3/recovered.h"

SfAddress EGSDisplayGetPointSector(const uint8_t *display,
                                   const int32_t *position)
{
    const SfListNode *node = (const SfListNode *)(uintptr_t)
        *(const SfAddress *)(display + 0x8c);
    while (node != NULL) {
        SfAddress object = node->value;
        const uint8_t *region = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(uintptr_t)(object + 0x10u);
        if ((*(const uint32_t *)(region + 0x28) & 0x01000000u) != 0u) {
            int32_t type = *(const int16_t *)(uintptr_t)
                (*(const SfAddress *)(region + 0x20) + 2u);
            if (type != -1 && type != 240) {
                int32_t x = position[0];
                if (*(const int32_t *)region < x &&
                    x < *(const int32_t *)(region + 0x10)) {
                    int32_t z = position[2];
                    if (*(const int32_t *)(region + 8) < z &&
                        z < *(const int32_t *)(region + 0x18))
                        return object;
                }
            }
        }
        node = (const SfListNode *)(uintptr_t)node->next;
    }
    return 0;
}

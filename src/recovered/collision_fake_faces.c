#include "sf3/recovered.h"

/* Preincrement retains the count reload before the loop counter advances. */
void CollisionClearFakeFaces(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *storage =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x120);
    int32_t *count = (int32_t *)(storage + 0x1f78);
    const uint8_t *list_owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    SfAddress *head = (SfAddress *)(list_owner + 0x28);
    int32_t index;
    for (index = -1; *count > ++index;) {
        SfAddress *link = head;
        SfAddress node = *link;
        if (node) {
            SfAddress wanted = (SfAddress)((uintptr_t)count + 4
                                          + (uint32_t)index * 48);
            while (node && node != wanted) {
                link = (SfAddress *)((uintptr_t)node + 4);
                node = *link;
            }
            if (node) {
                *link = *(const SfAddress *)((uintptr_t)node + 4);
            }
        }
    }
    *count = 0;
}

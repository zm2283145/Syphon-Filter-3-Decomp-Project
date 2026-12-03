#include "sf3/recovered.h"

void npcMovementGobjSetPathEndPoints(SfAddress gobj, uint32_t start, uint32_t end, uint32_t flag);

void npcTeleportToPoint(SfAddress gobj, uint32_t point)
{
    uint32_t *ai = *(uint32_t **)(uintptr_t)(gobj + 0x1cu);

    *(uint8_t *)((uintptr_t)ai + 0x12u) = point;
    if (ai[0] & 0x80) {
        npcMovementGobjSetPathEndPoints(gobj, point, point, 1);
        if (ai[0] & 0x100) {
            ai[1] |= 0x2000;
        }
        *(uint32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 8u) + 0x10u) = 0;
        *(uint32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 8u) + 0x18u) = 0;
    }
}


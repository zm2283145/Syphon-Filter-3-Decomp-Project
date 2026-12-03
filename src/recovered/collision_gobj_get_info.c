#include "sf3/recovered.h"

uint32_t CollisionGobjGetInfo(SfAddress gobj, uint32_t *info)
{
    SfAddress collision;

    if (gobj == 0) {
        return 0;
    }
    collision = *(SfAddress *)(uintptr_t)(gobj + 0xcu);
    if (collision != 0) {
        *info = *(uint32_t *)(uintptr_t)(collision + 0x160u);
        return 1;
    }
    return 0;
}

#include "sf3/recovered.h"

uint32_t CollisionGobjBasicInit(SfAddress gobj, int16_t mode, int32_t a, int32_t b, int32_t c, int32_t d)
{
    SfAddress collision;

    if (gobj == 0) {
        return 0;
    }
    collision = *(SfAddress *)(uintptr_t)(gobj + 0xcu);
    if (collision == 0) {
        return 0;
    }
    *(uint8_t *)(uintptr_t)(collision + 0x102u) = 2;
    *(int16_t *)(uintptr_t)(collision + 0x106u) = mode;
    if (a < 0) {
        a = 0;
    }
    if (b < 0) {
        b = 4096;
    }
    if (c < 0) {
        c = 0;
    }
    if (d < 0) {
        d = 4096;
    }
    *(int16_t *)(uintptr_t)(collision + 0x118u) = a;
    *(int16_t *)(uintptr_t)(collision + 0x11au) = b;
    *(int16_t *)(uintptr_t)(collision + 0x11cu) = c;
    *(int16_t *)(uintptr_t)(collision + 0x11eu) = d;
    *(uint32_t *)(uintptr_t)(collision + 0x154u) = 0;
    return 1;
}

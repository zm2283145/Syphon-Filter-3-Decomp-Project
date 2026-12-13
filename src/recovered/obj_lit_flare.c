#include <stdint.h>

extern void MultiPlayerLensFlare(uint32_t, uint8_t, uint16_t, int32_t, int32_t);

void SF3ObjLitUpdateFlare(uint8_t *object, uint32_t model, int32_t kind, uint32_t mode)
{
    uint32_t flags;
    uint32_t size;

    flags = object[0] & 0x80;
    if (flags)
        size = 8192;
    else if (kind == 98)
        size = 8192;
    else
        size = kind == 63 ? 778 : 0;
    if ((uint16_t)size != 0)
        MultiPlayerLensFlare(model, (uint8_t)mode, (uint16_t)size, 0, 0);
}

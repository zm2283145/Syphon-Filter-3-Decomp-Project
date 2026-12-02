#include "sf3/recovered.h"

int32_t EGSTextureSetSpriteTransparency(SfSprite *sprite, uint32_t mode)
{
    if (sprite == 0)
        return 0x16;
    sprite->flags &= ~0x40000000u;
    sprite->flags &= ~0x10000000u;
    sprite->flags &= ~0x20000000u;
    if (mode != 4u) {
        sprite->flags |= 0x40000000u;
        sprite->flags |= (mode & 3u) << 28;
    }
    return 0;
}

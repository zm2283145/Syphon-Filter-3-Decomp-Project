#include "sf3/recovered.h"

extern void GsGetTimInfo(uint32_t *data, uint32_t *output);

uint32_t EGSTextureCreate(SfSpriteRecord44 *texture)
{
    uint32_t *data = (uint32_t *)(uintptr_t)texture->word[0];
    uint32_t *info = &texture->word[3];
    if (data == 0 || data[0] != 16)
        return 19;
    GsGetTimInfo(data + 1, info);
    texture->word[10] = 0;
    ((uint8_t *)texture)[9] = 0;
    ((uint8_t *)texture)[8] = 0;
    return 0;
}

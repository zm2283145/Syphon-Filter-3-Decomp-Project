#include "sf3/recovered.h"

typedef struct SfTextureXY {
    int16_t x, y;
} SfTextureXY;

/* Screen origin added to sprite coordinates (descriptive guess name). */
extern SfTextureXY sf3_texture_origin;

uint32_t EGSTextureGetSpriteXY(SfMultiRecord44 *sprite, SfTextureXY *output)
{
    if (sprite == NULL)
        return 22;
    output->x = (int16_t)((uint16_t)sprite->field.x + (uint16_t)sf3_texture_origin.x);
    output->y = (int16_t)((uint16_t)sprite->field.y + (uint16_t)sf3_texture_origin.y);
    return 0;
}
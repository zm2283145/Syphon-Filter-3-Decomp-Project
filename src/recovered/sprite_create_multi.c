#include "sf3/recovered.h"

typedef struct SfMultiXY {
    int16_t x, y;
} SfMultiXY;

extern SfMultiXY sf3_texture_origin;
extern uint32_t EGSTextureGetSpriteXY(SfMultiRecord44 *sprite, SfMultiXY *output);

void SpriteCreateMulti(SfSpriteMulti *multi, int32_t count, SfMultiRecord44 *sprites)
{
    SfMultiXY position;
    int32_t j = count;
    multi->y = 0;
    multi->x = 0;
    multi->sprites = (uint32_t)(uintptr_t)sprites;
    multi->count = count;
    if (count > 0) {
        for (--j; j != -1; --j) {
            EGSTextureGetSpriteXY(sprites++, &position);
            multi->x += position.x - sf3_texture_origin.x;
            multi->y += position.y - sf3_texture_origin.y;
        }
        multi->x = (int16_t)(multi->x / count);
        multi->y = (int16_t)(multi->y / count);
    }
}
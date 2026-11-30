#include "sf3/recovered.h"

void TextSpriteInitialize(uint8_t *sprites, uint32_t count)
{
    /* Retail reserves eight stack bytes; the original local is unknown. */
    volatile uint8_t frame[8];
    uint8_t *word = sprites;
    int32_t i = (int32_t)count - 1;
    if (count != 0) {
        do {
            sprites[15] = 8;
            sprites[4] = 0;
            sprites[5] = 0;
            sprites[6] = 0;
            sprites += 16;
            *(uint32_t *)word = 0;
            word += 16;
        } while (--i != -1);
    }
}

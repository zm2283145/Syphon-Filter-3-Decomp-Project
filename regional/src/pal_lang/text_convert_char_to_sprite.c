/* Localized PAL version of src/recovered/text_convert_char_to_sprite.c. Address notes below refer to that source. */
#include "sf3/recovered.h"

uint8_t iTextConvertCharToSprite(int32_t characterCode, void *glyph, int32_t miniMode)
{
    extern uint8_t *iTextGetCharUVCoords(uint8_t c);
    uint8_t *sprite = glyph;
    const uint8_t *coords = iTextGetCharUVCoords(characterCode);

    sprite[15] = 8;
    if (coords) {
        const volatile uint8_t *cell = coords;
        register uint8_t u __asm__("$3") = cell[0];
        register uint8_t v __asm__("$4") = cell[1];
        register uint8_t width __asm__("$2") = cell[2];
        register uint32_t spacing __asm__("$3");

        /* The retail spacing calculation widens the width separately from the byte store. */
        __asm__("" : "=r"(u), "=r"(v), "=r"(width) : "0"(u), "1"(v), "2"(width));
        sprite[12] = u;
        __asm__("" : "=r"(spacing) : "0"((uint32_t)width) : "memory");
        sprite[14] = width;
        sprite[13] = v;
        if ((uint8_t)miniMode)
            return spacing + 1;
        return spacing + 2;
    }
    sprite[14] = 0;
    return 0;
}

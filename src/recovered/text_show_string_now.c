#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

typedef struct SfTextGlyphColor16 {
    uint8_t pad_00[4];
    uint8_t red_04;
    uint8_t green_05;
    uint8_t blue_06;
    uint8_t pad_07[9];
} SfTextGlyphColor16;

void TextShowStringNow(uint32_t id)
{
    SfTextStringView *string = iGetString(id);
    int32_t i;

    if (string != NULL) {
        string->unknown_04 = 0;
        for (i = 0; i < string->count; i++) {
            ((SfTextGlyphColor16 *)(uintptr_t)string->glyphs)[i].red_04 = 255;
            ((SfTextGlyphColor16 *)(uintptr_t)string->glyphs)[i].green_05 = 255;
            ((SfTextGlyphColor16 *)(uintptr_t)string->glyphs)[i].blue_06 = 255;
        }
    }
}

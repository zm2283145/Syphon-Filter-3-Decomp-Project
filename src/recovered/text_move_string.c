#include "sf3/recovered.h"

void iMoveString(SfTextStringView *string, int32_t x, int32_t y)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    uint32_t delta;
    string->anchor_x = (int16_t)x;
    delta = (uint32_t)y - (uint32_t)(int32_t)first->y;
    iPlaceString(string);
    if (string->count != 0)
        iTranslateString((uint8_t *)string, 0, (int32_t)delta);
    else
        ((SfTextGlyphView *)(uintptr_t)string->glyphs)->y = (int16_t)y;
}

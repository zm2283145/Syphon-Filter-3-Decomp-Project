#include "sf3/recovered.h"

void iPlaceString(SfTextStringView *string)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    SfTextGlyphView *last = first;
    while ((SfAddress)(uintptr_t)first <
           string->glyphs + ((uint32_t)string->count << 4)) {
        int32_t delta;
        while ((last + 1)->x > last->x &&
               last < (SfTextGlyphView *)(uintptr_t)string->glyphs +
                      (string->count - 1))
            ++last;
        if (string->flags & 0x40)
            delta = string->anchor_x - (last->x + last->width);
        else if (string->flags & 8)
            delta = string->anchor_x -
                ((last->x + last->width - first->x) / 2 + first->x);
        else
            delta = string->anchor_x - first->x;
        if (delta != 0) {
            while ((SfAddress)(uintptr_t)first <= (SfAddress)(uintptr_t)last) {
                first->x += delta;
                ++first;
            }
        } else
            first = last + 1;
        ++last;
    }
}

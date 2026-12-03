#include "sf3/recovered.h"

typedef struct SfTextGlyph16 {
    uint8_t pad_00[4];
    uint8_t red_04;
    uint8_t green_05;
    uint8_t blue_06;
    uint8_t pad_07[9];
} SfTextGlyph16;

void iTextDeleteString(SfTextStringView *string)
{
    int32_t count;
    SfTextStringView *next;
    SfTextGlyph16 *glyph;

    if (string != NULL) {
        count = string->count;
        next = (SfTextStringView *)(uintptr_t)string->next;
        glyph = (SfTextGlyph16 *)(uintptr_t)string->glyphs;
        if (next != NULL) {
            iTextDeleteString(next);
        }
        for (; count > 0; count--) {
            glyph->blue_06 = 0;
            glyph->green_05 = 0;
            glyph->red_04 = 0;
            EGSDisplayDeleteChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)glyph++);
        }
        string->glyphs = 0;
        string->flags = 0;
        string->next = 0;
        string->count = 0;
        string->deadline_08 = 0;
    }
}

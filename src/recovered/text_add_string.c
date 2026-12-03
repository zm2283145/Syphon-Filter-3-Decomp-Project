#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_add_string.c, SF2 retail 0x800A6B7C); names from the SF2 SYPHON.MAP. */

int32_t TextAddString(uint32_t id, SfAddress text, uint32_t flags, int32_t duration)
{
    extern int32_t iTextAddStringCommon(SfTextWindowView *window, SfAddress text, uint32_t flags, int32_t duration, uint16_t *x, uint16_t *y);
    uint16_t x;
    uint16_t y;
    SfTextWindowView *window = sf3_text_window_for_index(id);
    int32_t ticket;
    uint8_t *string;
    if (window == 0) {
        return -1;
    }
    iTextGetWindowOffsets((const uint8_t *)window, &x, &y);
    ticket = iTextAddStringCommon(window, text, flags, duration, &x, &y);
    if (ticket != -1) {
        string = iGetString(ticket);
        *(SfAddress *)(string + 24) = 0;
        EGSListAddToEnd(&window->strings, 0, (uint32_t)(uintptr_t)string);
        if (window->flags & 4) {
            string[0x14] |= 8;
            *(int16_t *)(string + 14) += window->width / 2;
            iPlaceString((SfTextStringView *)string);
        } else if (window->flags & 8) {
            string[0x14] |= 0x40;
            *(int16_t *)(string + 14) += window->width;
            iPlaceString((SfTextStringView *)string);
        }
    }
    return ticket;
}

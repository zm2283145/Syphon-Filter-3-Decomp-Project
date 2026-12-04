#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_string_speed.c, SF2 retail 0x800A70D8); names from the SF2 SYPHON.MAP. */

int32_t TextAddMovableString(SfAddress text, uint32_t flags)
{
    extern SfAddress mPersistentText;
    extern int32_t iTextAddStringCommon(uint32_t a, SfAddress text, uint32_t flags, uint32_t d, int16_t *x, int16_t *y);
    int16_t x;
    int16_t y;
    int32_t ticket;
    uint8_t *string;
    y = 400;
    x = 400;
    ticket = iTextAddStringCommon(0, text, flags, 0, &x, &y);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

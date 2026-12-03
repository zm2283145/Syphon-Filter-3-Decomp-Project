#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_string_speed.c, SF2 retail 0x800A7038); names from the SF2 SYPHON.MAP. */

int32_t TextAddPersistentString(SfAddress text, int32_t duration, int16_t x, int16_t y)
{
    extern SfAddress mPersistentText;
    extern int32_t iTextAddStringCommon(uint32_t a, SfAddress text, int32_t flags, int32_t duration, int16_t *x, int16_t *y);
    int16_t px = x;
    int16_t py = y;
    int32_t ticket;
    uint8_t *string;
    if (duration == 0) {
        return -1;
    }
    ticket = iTextAddStringCommon(0, text, -1, duration, &px, &py);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

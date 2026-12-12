#include "sf3/text.h"

/* Ported from the SF2 repository source (src/recovered/text_string_speed.c, SF2 retail 0x800A70D8); names from the SF2 SYPHON.MAP. */

int32_t TextAddMovableString(SfAddress text, uint32_t flags)
{
    extern SfTextStringView *iGetString(uint32_t id);
    extern SfAddress mPersistentText;
    int16_t x;
    int16_t y;
    int32_t ticket;
    uint8_t *string;
    y = 400;
    x = 400;
    ticket = iTextAddStringCommon(0, (uint8_t *)(uintptr_t)text, (int32_t)flags, 0, &x, &y);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = (uint8_t *)iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

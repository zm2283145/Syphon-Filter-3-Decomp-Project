#include "sf3/text.h"

/* Ported from the SF2 repository source (src/recovered/text_string_speed.c, SF2 retail 0x800A7038); names from the SF2 SYPHON.MAP. */

int32_t TextAddPersistentString(SfAddress text, int32_t duration, int16_t x, int16_t y)
{
    extern SfTextStringView *iGetString(uint32_t id);
    extern SfAddress mPersistentText;
    int16_t px = x;
    int16_t py = y;
    int32_t ticket;
    uint8_t *string;
    if (duration == 0) {
        return -1;
    }
    ticket = iTextAddStringCommon(0, (uint8_t *)(uintptr_t)text, -1,
                                  (void *)(uintptr_t)(uint32_t)duration, &px, &py);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = (uint8_t *)iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

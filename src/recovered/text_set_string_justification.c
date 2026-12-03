#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextSetStringJustification(uint32_t id, uint32_t justification)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        if (justification == 0) {
            string->flags = (string->flags | 8) & ~0x40;
        } else if (justification == 1) {
            string->flags = (string->flags | 0x40) & ~8;
        } else {
            string->flags &= ~0x48;
        }
        iPlaceString(string);
    }
}

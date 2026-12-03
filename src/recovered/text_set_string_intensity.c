#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        string->unknown_10[0] = red;
        string->unknown_10[1] = green;
        string->unknown_10[2] = blue;
        iMaybeTextUpdate();
    }
}

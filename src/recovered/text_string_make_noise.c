#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextStringMakeNoise(uint32_t id, uint8_t noise)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        if (noise) {
            string->flags |= 4;
        } else {
            string->flags &= ~4;
        }
    }
}

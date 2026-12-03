#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextMoveString(uint32_t id, int32_t x, int32_t y)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        iMoveString(string, x, y);
    }
}


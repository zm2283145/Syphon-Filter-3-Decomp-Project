#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextRemoveString(uint32_t id)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        iTextRemoveString(string);
        iMaybeTextUpdate();
    }
}

#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);
uint32_t iTextStringRect(SfTextStringView *string, void *rect);

uint32_t TextStringRect(uint32_t id, void *rect)
{
    SfTextStringView *string = iGetString(id);

    if (string == NULL) {
        return 0;
    }
    return iTextStringRect(string, rect);
}

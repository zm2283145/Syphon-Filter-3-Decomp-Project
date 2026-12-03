#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

uint32_t TextStringLength(uint32_t id, uint32_t all)
{
    SfTextStringView *string = iGetString(id);
    uint32_t length = 0;

    if (all) {
        for (; string != NULL; string = (SfTextStringView *)(uintptr_t)string->next) {
            length += string->count;
        }
    } else if (string != NULL) {
        length = string->count;
    }
    return length;
}

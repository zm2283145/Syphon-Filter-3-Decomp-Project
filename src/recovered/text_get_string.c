#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id)
{
    int32_t index = id & 0xff;
    SfTextStringView *string = &mStringCache[index];

    if ((id >> 8) != string->unknown_15[0]) {
        return NULL;
    }
    return index < 64 ? string : NULL;
}


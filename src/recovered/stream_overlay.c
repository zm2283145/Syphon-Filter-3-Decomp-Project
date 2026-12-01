#include "sf3/recovered.h"

int32_t StreamOverlay(const char *name, SfAddress destination, uint32_t capacity,
                      uint32_t context, SfAddress completion)
{
    SfCdFileInfo entry;
    uint32_t rounded;
    if (EGSFileSearchCD(&entry, name) == 0)
        return 0;
    rounded = entry.size;
    rounded = ((rounded + 2047u) >> 11) << 11;
    if (capacity < rounded)
        return 0;
    DataStream(destination, (uint32_t)CdPosToInt((const uint8_t *)&entry),
               rounded >> 11, context, completion);
    return 1;
}

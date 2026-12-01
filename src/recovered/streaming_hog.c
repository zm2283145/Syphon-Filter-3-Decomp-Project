#include "sf3/recovered.h"

int32_t OpenHogForStreaming(const char *name, SfHogSectorHeaderView *header)
{
    SfCdFileInfo entry;
    register int32_t status __asm__("$2");
    if (EGSFileSearchCD(&entry, name) != 0) {
        sf3_stream_hog_header = (SfAddress)(uintptr_t)header;
        sf3_stream_hog_sector = (uint32_t)CdPosToInt((const uint8_t *)&entry);
        status = 0;
    } else
        status = 5;
    __asm__("" : "=r"(status) : "0"(status));
    return status;
}

int32_t StreamHogBlock(const char *name, SfAddress destination, uint32_t capacity,
                       uint32_t context, SfAddress completion)
{
    uint32_t offset;
    uint32_t size;
    if ((uint8_t)EGSHogGetBlockInfoFromHeader(
            (SfHogSectorHeaderView *)(uintptr_t)sf3_stream_hog_header,
            name, &offset, &size) == 0)
        return 5;
    if (context == 0xcd00cd00u)
        size = capacity;
    else if (capacity < size)
        return 31;
    DataStream(destination, sf3_stream_hog_sector + (offset >> 11), size >> 11,
               context, completion);
    return 0;
}

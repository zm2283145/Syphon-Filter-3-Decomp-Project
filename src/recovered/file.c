#include "sf3/recovered.h"

uint32_t EGSHogGetBlockCount(const SfHog *hog)
{
    const SfHogHeader *header;
    if (hog == NULL)
        return 1;
    header = (const SfHogHeader *)(uintptr_t)hog->header;
    if (header == NULL)
        return 1;
    return header->block_count;
}

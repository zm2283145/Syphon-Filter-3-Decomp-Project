#include "sf3/recovered.h"

extern int32_t movieStreamBufferSectorCount;

int32_t MovieSetStreamBufferNumSectors(int32_t sector_count)
{
    movieStreamBufferSectorCount = sector_count;
    return 0;
}

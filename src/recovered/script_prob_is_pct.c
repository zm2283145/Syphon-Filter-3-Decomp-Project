#include "sf3/script.h"

int32_t rand(void);

uint32_t ssProbIsPct(uint16_t percent)
{
    return rand() % 100 <= percent;
}

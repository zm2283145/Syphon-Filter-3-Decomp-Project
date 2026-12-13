#include "sf3/recovered.h"

extern volatile uint32_t gExeTick;

uint8_t GameSysIsTime(uint32_t start, uint32_t duration)
{
    return gExeTick - start >= duration;
}

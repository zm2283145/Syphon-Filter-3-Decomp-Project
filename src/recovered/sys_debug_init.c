#include "sf3/recovered.h"

uint32_t EGSDebugInit(uint32_t value)
{
    sf3_debug_flags.flag_02 = (uint8_t)value;
    return 0;
}

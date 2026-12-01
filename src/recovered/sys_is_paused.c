#include "sf3/recovered.h"

int32_t SysIsPaused(void)
{
    uint32_t state = sf3_system_state;
    uint32_t paused = 0;
    if (state != 0 && state - 5u >= 2u)
        paused = state != 9;
    return paused;
}

#include "sf3/script.h"

uint32_t ssTimerIsEqual(uint16_t timer, int32_t value)
{
    return ssCurrentScript->timers_10[timer] == value;
}

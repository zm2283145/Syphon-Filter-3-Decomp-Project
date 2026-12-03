#include "sf3/script.h"

void ssTimerSet(uint16_t timer, int16_t value)
{
    ssCurrentScript->timers_10[timer] = value;
}

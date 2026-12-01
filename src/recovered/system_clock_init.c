#include "sf3/recovered.h"

uint32_t EGSDeviceCounterInitSystemClock(void)
{
    sf3_clock_counter_word = 0;
    gCounterCallbackList = 0;
    gIsCounterCallbackCodeInProgress = 0;
    VSyncCallback((SfAddress)(uintptr_t)sf3_clock_callback_entry);
    return 0;
}

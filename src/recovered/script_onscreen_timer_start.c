#include "sf3/script.h"

void LevelTimerEndCallback(void);
void InterfaceStartCountdown(uint32_t mode, int16_t time, uint32_t flags, void (*callback)(void));

void ssOnScreenTimerStart(int16_t time)
{
    InterfaceStartCountdown(0, time, 0, LevelTimerEndCallback);
}

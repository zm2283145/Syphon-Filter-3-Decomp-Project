#include "sf3/recovered.h"

void SysReallyHalt(void)
{
    uint32_t state = gSysHaltState;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    if (state == 3)
        SysStopAllSongs();
    else if (state != 4)
        SysStopSound();
    if (state == 5)
        iSysCloseWindows();
    SysStatePush(2);
    TextInitialize(0);
}

void SysHalt(uint32_t state)
{
    gSysHaltState = (uint8_t)state;
}

#include "sf3/recovered.h"

uint32_t EGSDeviceCounterSetPeriodicCallback(SfAddress callback, uint32_t value,
                                           SfAddress *output)
{
    uint8_t previous_flag = gIsCounterCallbackCodeInProgress;
    uint32_t *node;
    SfAddress previous_head;

    if (!callback || !value)
        return 1;
    gIsCounterCallbackCodeInProgress = 1;
    node = (uint32_t *)(uintptr_t)FindFreeCallback();
    if (!node || (SfAddress)(uintptr_t)node == 0xFFFFFFFFu) {
        gIsCounterCallbackCodeInProgress = previous_flag;
        return 3;
    }
    previous_head = gCounterCallbackList;
    node[0] = callback;
    node[1] = value;
    node[2] = value;
    gCounterCallbackList = (SfAddress)(uintptr_t)node;
    node[3] = previous_head;
    *output = (SfAddress)(uintptr_t)node;
    gIsCounterCallbackCodeInProgress = previous_flag;
    return 0;
}

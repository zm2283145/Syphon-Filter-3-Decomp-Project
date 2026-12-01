#include "sf3/recovered.h"

SfAddress FindFreeCallback(void)
{
    int32_t index;

    if (!sf3_callbacks_initialized) {
        sf3_callbacks_initialized = 1;
        for (index = 4; index >= 0; --index)
            gCallbackArray[index][1] = 0xCACACACAu;
    }
    for (index = 0; index < 5; ++index) {
        if (gCallbackArray[index][1] == 0xCACACACAu) {
            gCallbackArray[index][1] = 0;
            return (SfAddress)(uintptr_t)gCallbackArray[index];
        }
    }
    return 0;
}

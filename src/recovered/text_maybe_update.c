#include "sf3/recovered.h"

void iMaybeTextUpdate(void)
{
    uint32_t paused = (uint8_t)SysIsPaused();
    if ((gSystemTick[0] + 1u < mNextUpdate && paused == 0) ||
        mNextUpdate < gSystemTick[0]) {
        if (mNextUpdate != 0xffffffffu)
            EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf3_text_update_entry,
                                     0, 0);
        SysPostMessage(29, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
        mNextUpdate = gSystemTick[0] + 1u;
    }
}

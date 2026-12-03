/* SF3 retail BIN/TITLE2.OVL +0x4930. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void iTitlePushMode(int32_t mode);

void Title2PushModeIfSet_4930(int32_t enable)
{
    if (enable) {
        iTitlePushMode(7);
    }
}

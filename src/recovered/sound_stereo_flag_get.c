#include "sf3/recovered.h"

/* mStereoModeFlag is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern uint8_t mStereoModeFlag;

uint32_t SysSoundGetStereoFlag(void)
{
    return mStereoModeFlag;
}

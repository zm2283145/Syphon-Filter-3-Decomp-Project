#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_stereo_flag_get.c); names from the SF2 SYPHON.MAP. */
int32_t SysSoundGetStereoFlag(void)
{
    extern uint8_t mStereoModeFlag;
    return mStereoModeFlag == 0;
}
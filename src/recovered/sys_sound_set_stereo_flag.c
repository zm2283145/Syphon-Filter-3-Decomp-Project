#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_master_stereo.c, SF2 retail 0x8008CC3C); names from the SF2 SYPHON.MAP. */

void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t mStereoModeFlag;
    extern void snd_SetPlaybackMode(int32_t);
    mStereoModeFlag = flag == 0;
    snd_SetPlaybackMode(mStereoModeFlag);
}

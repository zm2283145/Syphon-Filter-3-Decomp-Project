#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_level_game_over_fade.c with SF3 field offsets/constants (11->12); names from the SF2 SYPHON.MAP. */

void iLevelGameOverFade(void)
{
    extern unsigned char mGameOverFadeFlag;
    if (!mGameOverFadeFlag) {
        mGameOverFadeFlag = 1;
        InterfaceSetMode(0, 0);
        InterfaceSetMode(0, 12);
        InterfaceSetDoneCallback(0, (SfAddress)LevelDoRestart);
    }
}

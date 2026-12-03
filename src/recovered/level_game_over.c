#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_game_over.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LevelGameOver(void)
{
    extern unsigned char mMissionFailedMsgFlag;
    extern void iLevelGameOverFade(int);
    if (!mMissionFailedMsgFlag)
        iLevelGameOverFade(0);
}

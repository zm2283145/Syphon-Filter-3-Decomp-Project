/* LevelGameOverMsg: name by position from the SF2 prototype SYPHON.MAP; mGameOverMsgFlag and gLevelGameOverText are GUESSED names. */
#include <stdint.h>
extern uint8_t gMultiPlayerFlag[];
extern uint8_t mGameOverMsgFlag;
extern uint8_t mMissionFailedMsgFlag;
extern uint8_t gMissionFailed[];
extern char *gLevelGameOverText[];
extern int strlen(const char *);
extern void LevelMissionCenterMsg(char *text, int width, int flag);

void LevelGameOverMsg(void)
{
    char **text;
    if (gMultiPlayerFlag[0]) return;
    if (mGameOverMsgFlag) return;
    gMissionFailed[0] = 1;
    mGameOverMsgFlag = 1;
    if (mMissionFailedMsgFlag) return;
    text = gLevelGameOverText;
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 84, 0);
}


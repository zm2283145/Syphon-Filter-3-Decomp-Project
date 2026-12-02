#include "sf3/recovered.h"

extern int32_t mTitleMode;
extern int32_t mContinueToNextLevel;
extern void iTitleStart(void);
extern void iTitlePushMode(int);

void TitleSaveScreen(uint32_t nextLevel)
{
    mContinueToNextLevel = nextLevel;
    if (mTitleMode == 16) {
        iTitleStart();
        iTitlePushMode(0);
    }
    iTitlePushMode(2);
    iTitlePushMode(5);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}

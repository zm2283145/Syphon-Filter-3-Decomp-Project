/* SF3 retail BIN/TITLE2.OVL +0x21CC: iTitlePushMode (SF2 SYPHON.MAP name; SF3 callers
 * already bind this address as iTitlePushMode). */
#include "sf2/recovered.h"

typedef struct TitleModeStackEntry {
    int16_t item;
    int16_t mode;
} TitleModeStackEntry;

extern int32_t mTitleMode;
extern int32_t mTitleModeStackDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iTitleSetMode(int32_t mode);

void iTitlePushMode(int32_t mode)
{
    if (mTitleMode != 3) {
        mTitleModeStack[mTitleModeStackDepth].mode = mTitleMode;
        mTitleModeStack[mTitleModeStackDepth++].item = mCurItem;
    }
    iTitleSetMode(mode);
}

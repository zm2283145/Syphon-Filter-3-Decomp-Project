/* SF3 retail BIN/TITLE2.OVL +0x223C: iTitlePopMode (SF2 SYPHON.MAP name; SF3 callers
 * bind this address as iTitlePopMode). */
#include "sf2/recovered.h"

typedef struct TitleModeStackEntry {
    int16_t item;
    int16_t mode;
} TitleModeStackEntry;

extern int32_t mTitleMode;
extern int32_t mTitleModeStackDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iOperationFlush(void);
extern void iTitleSetMode(int32_t mode);

void iTitlePopMode(void)
{
    if (mTitleModeStackDepth >= 2) {
        if (mTitleMode != 1 && mTitleMode != 5 && mTitleMode != 7) {
            iOperationFlush();
        }
        mTitleModeStackDepth--;
        while (mTitleModeStack[mTitleModeStackDepth].mode == 5) {
            mTitleModeStackDepth--;
        }
        iTitleSetMode(mTitleModeStack[mTitleModeStackDepth].mode);
        mCurItem = mTitleModeStack[mTitleModeStackDepth].item;
    }
}

#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mTitleModeDepth=0x80157420
// SYM mCurItem=0x80157424
// SYM mTitleModeStack=0x8015E590
// SYM iTitleSetMode=0x80151A08
typedef struct TitleModeStackEntry { int16_t item; int16_t mode; } TitleModeStackEntry;
extern int32_t mTitleMode;
extern int32_t mTitleModeDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iTitleSetMode(int32_t mode);

void iTitlePushMode(int32_t mode)
{
    if (mTitleMode != 3) {
        mTitleModeStack[mTitleModeDepth].mode = mTitleMode;
        mTitleModeStack[mTitleModeDepth++].item = mCurItem;
    }
    iTitleSetMode(mode);
}

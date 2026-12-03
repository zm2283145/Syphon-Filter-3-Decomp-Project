#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mTitleModeDepth=0x80157420
// SYM mCurItem=0x80157424
// SYM mTitleModeStack=0x8015E590
// SYM iTitleSetMode=0x80151A08
// SYM TitleCallee_801522D0=0x801522D0
typedef struct TitleModeStackEntry { int16_t item; int16_t mode; } TitleModeStackEntry;
extern int32_t mTitleMode;
extern int32_t mTitleModeDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iTitleSetMode(int32_t mode);
extern void TitleCallee_801522D0(void);

void iTitlePopMode(void)
{
    if (mTitleModeDepth < 2)
        return;
    if (mTitleMode != 1 && mTitleMode != 5 && mTitleMode != 7)
        TitleCallee_801522D0();
    mTitleModeDepth--;
    while (mTitleModeStack[mTitleModeDepth].mode == 5)
        mTitleModeDepth--;
    iTitleSetMode(mTitleModeStack[mTitleModeDepth].mode);
    mCurItem = mTitleModeStack[mTitleModeDepth].item;
}

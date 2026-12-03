/* SF3 retail BIN/TITLE2.OVL +0x27E0. Name is a guess; body equals the save-finished branch
 * of SF2 iSaveReallyComplete (mData+0x9A7C = 6, pop mode unless mode 8, kill both cursors). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t mTitleMode;
extern void iTitlePopMode(void);
extern void iKillCursor(int32_t cursor);

void Title2SaveFinished_27E0(void)
{
    *(int32_t *)(mData + 0x9A7C) = 6;
    if (mTitleMode != 8) {
        iTitlePopMode();
    }
    iKillCursor(0);
    iKillCursor(1);
}

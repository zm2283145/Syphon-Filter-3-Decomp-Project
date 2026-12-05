/* SF3 retail BIN/TITLE.OVL +0x10B8: iTitleSetMode, a 236-byte .text.
 * No SF1/SF2 source; written from the retail disassembly in the form of the
 * matched TITLE2 iTitleSetMode (title2_i_title_set_mode.c), without the TITLE2
 * multiplayer branch. The name is the one the existing TITLE rows
 * (iTitlePushMode, iTitlePopMode) already link at 0x80151A08. */
#include "sf2/recovered.h"

typedef struct SfTitleModeDesc {
    uint8_t unknown_00[16];
    void (*leave)(void);
    uint8_t unknown_14[12];
} SfTitleModeDesc;

extern SfTitleModeDesc mTitleModeTable[];
extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern int32_t mCurItem;
extern int32_t D_80158F00[4];
extern int32_t D_80158F20[4];
extern int32_t mTitleSelection[12];
extern void iRemoveWindows(void);

void iTitleSetMode(int32_t mode)
{
    int32_t i;

    if (mTitleModeTable[mTitleMode].leave != 0)
        mTitleModeTable[mTitleMode].leave();
    mTitleMode = mode;
    if (mode != 8) {
        mNewMenu = 1;
        mCurItem = 0;
    }
    if (mode == 0) {
        D_80158F00[3] = 0;
        D_80158F00[2] = 0;
        D_80158F00[1] = 0;
        D_80158F00[0] = 0;
        D_80158F20[3] = 0;
        D_80158F20[2] = 0;
        D_80158F20[1] = 0;
        D_80158F20[0] = 0;
        for (i = 0; i < 6; i++) {
            mTitleSelection[i * 2] = mTitleSelection[i * 2 + 1] = 0;
        }
    }
    iRemoveWindows();
}

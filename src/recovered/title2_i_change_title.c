/* SF3 retail BIN/TITLE2.OVL +0x4D30: iChangeTitle. Ported from the SF2 recovered
 * src/recovered/title_overlay_round43.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iChangeTitle(int item)
{
    typedef struct TitleDataView {
        uint8_t unused[0x9A7C];
        int32_t state;
    } TitleDataView;
    typedef struct TitleModeEntry {
        int32_t flags;
        uint8_t unused[28];
    } TitleModeEntry;
    extern TitleDataView *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t mCurItem;
    extern TitleModeEntry mModes[15];
    extern int32_t mNewMenu;
    extern void SysPlaySong(int, int, int, int);

    if (item == 1) {
        if (mData->state || !mNumSyphonFiles)
            item = item - mCurItem + 1;
    }
    if (item < mModes[0].flags && item >= 0) {
        if (!mNewMenu)
            SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
}

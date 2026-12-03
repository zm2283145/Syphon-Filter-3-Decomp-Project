/* SF3 retail BIN/TITLE2.OVL +0x52EC. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t title2ItemCount_8015CE24;
extern int32_t title2Silent_8015E580;
extern int32_t mCurItem;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);

void Title2SelectItem_52EC(int32_t item)
{
    if (item < title2ItemCount_8015CE24 && item >= 0) {
        if (!title2Silent_8015E580) {
            SysPlaySong(5, 2, 0, 0);
        }
        mCurItem = item;
    }
}

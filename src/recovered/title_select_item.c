#include "sf3/recovered.h"

// SYM titleItemCount_80157574=0x80157574
// SYM mNewMenu=0x8015E580
// SYM SysPlaySong=0x8008FA58
// SYM mCurItem=0x80157424
extern int32_t titleItemCount_80157574;
extern int32_t mNewMenu;
extern int32_t mCurItem;
extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);

void iTitleSelectItem(int32_t item)
{
    if (item < titleItemCount_80157574 && item >= 0) {
        if (!mNewMenu)
            SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
}

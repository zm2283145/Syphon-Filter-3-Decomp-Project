#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM titleWord_80157374=0x80157374
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM TitleCallee_801540FC=0x801540FC
typedef struct TitleMenuView { uint8_t unknown0[20]; SfAddress *sprites; } TitleMenuView;
typedef struct TitleModeEntry { int32_t count; TitleMenuView *menu; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern int32_t titleWord_80157374;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_801540FC(int32_t a, SfAddress *sprites, int32_t item);

void iTitleHighlightItem(int32_t item)
{
    SfAddress *sprites;

    if (mTitleMode == 1 && titleWord_80157374 != 2)
        return;
    sprites = mModes[mTitleMode].menu->sprites;
    if (item < mModes[mTitleMode].count && item >= 0) {
        TitleCallee_800AAC44(sprites[mCurItem[0]], 110, 130, 200);
        {
            int32_t *current = mCurItem;
            *current = item;
            TitleCallee_800AAC44(sprites[mCurItem[0]], 180, 180, 240);
            TitleCallee_801540FC(0, sprites, *current);
        }
    }
}

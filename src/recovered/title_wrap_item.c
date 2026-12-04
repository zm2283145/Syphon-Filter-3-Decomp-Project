#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM TitleCallee_801540FC=0x801540FC
typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_801540FC(int32_t a, SfAddress *sprite, int32_t c);

void iTitleWrapItem(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TitleCallee_800AAC44(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TitleCallee_800AAC44(*row->sprite, 180, 180, 240);
    TitleCallee_801540FC(0, row->sprite, 0);
}

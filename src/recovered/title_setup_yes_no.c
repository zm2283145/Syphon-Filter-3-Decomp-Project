#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM mData=0x8015E5F0
// SYM TitleCallee_80062D10=0x80062D10
// SYM TitleCallee_800A8700=0x800A8700
// SYM TitleCallee_800A8B48=0x800A8B48
// SYM TitleCallee_800A8A40=0x800A8A40
// SYM TitleCallee_800AAC44=0x800AAC44
typedef struct TitleRow { int32_t kind; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem;
extern uint8_t *mData;
extern void TitleCallee_80062D10(int32_t a, int32_t b);
extern SfAddress TitleCallee_800A8700(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TitleCallee_800A8B48(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TitleCallee_800A8A40(SfAddress window, int32_t a);
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);

void iTitleSetupYesNo(void)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row = mode->rows;
    SfAddress window;
    int32_t i;

    TitleCallee_80062D10(0, 10);
    window = TitleCallee_800A8700(-114, -38, 220, 99);
    TitleCallee_800A8B48(window, 110, 130, 200);
    TitleCallee_800A8A40(window, 0);
    *(SfAddress *)(mData + 0x8004) = window;
    TitleCallee_800AAC44(*row->sprite, 180, 180, 240);
    if (mode->count >= 2) {
        row++;
        if (row->kind == 1) {
            for (i = 0; i < 2; i++) {
                if (i == mCurItem)
                    TitleCallee_800AAC44(row->sprite[i], 180, 180, 240);
                else
                    TitleCallee_800AAC44(row->sprite[i], 110, 130, 200);
            }
        }
    }
}

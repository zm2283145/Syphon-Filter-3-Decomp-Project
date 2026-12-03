#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM SysPlaySong=0x8008FA58
// SYM mCurItem=0x80157424
// SYM iTitlePushMode=0x80151AF4
// SYM TitleCallee_80154060=0x80154060
// SYM TitleCallee_800A86B4=0x800A86B4
// SYM TitleCallee_800A8700=0x800A8700
// SYM TitleCallee_800A8B48=0x800A8B48
// SYM TitleCallee_800A8A40=0x800A8A40
// SYM TitleCallee_801521EC=0x801521EC
// SYM TitleCallee_80152E3C=0x80152E3C
// SYM TitleCallee_80062D10=0x80062D10
extern uint8_t *mData;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern int32_t mCurItem;
extern void iTitlePushMode(int32_t mode);
extern void TitleCallee_80154060(void);
extern void TitleCallee_800A86B4(uint8_t *data, int32_t value);
extern SfAddress TitleCallee_800A8700(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TitleCallee_800A8B48(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TitleCallee_800A8A40(SfAddress window, int32_t a);
extern void TitleCallee_801521EC(int32_t value);
extern void TitleCallee_80152E3C(int32_t value);
extern void TitleCallee_80062D10(int32_t a, int32_t b);

void iTitleExecuteSaveMenu(void)
{
    SfAddress window;

    if (*(int32_t *)(mData + 0x9A7C) == 6) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
        iTitlePushMode(10);
        break;
    case 1:
        TitleCallee_80154060();
        TitleCallee_800A86B4(mData + 0x8098, 410);
        window = TitleCallee_800A8700(-114, -38, 220, 99);
        TitleCallee_800A8B48(window, 110, 130, 200);
        TitleCallee_800A8A40(window, 0);
        *(SfAddress *)(mData + 0x8004) = window;
        TitleCallee_801521EC(6);
        TitleCallee_80152E3C(1);
        iTitlePushMode(5);
        TitleCallee_80062D10(0, 10);
        break;
    }
}

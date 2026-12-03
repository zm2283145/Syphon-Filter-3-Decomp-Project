#include "sf3/recovered.h"

// SYM menuCount_8014F460=0x8014F460
// SYM MenuCallee_80147988=0x80147988
// SYM SysPlaySong=0x8008FA58
// SYM menuSprites_8014F45C=0x8014F45C
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM MenuCallee_800AA2B4=0x800AA2B4
// SYM MenuCallee_80147A78=0x80147A78
extern uint32_t menuCount_8014F460;
extern void MenuCallee_80147988(int32_t a, int32_t b, int32_t c, int32_t d);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern SfAddress *menuSprites_8014F45C;
extern int32_t menuSelection_8014F1E8;
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern int32_t MenuCallee_800AA2B4(SfAddress sprite, int32_t a);
extern void MenuCallee_80147A78(int32_t value);

void MenuFunction_02A34(int32_t item)
{
    SfAddress *sprites;

    if (menuCount_8014F460 < 2) {
        MenuCallee_80147988(0, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 2, 0, 0);
    sprites = menuSprites_8014F45C;
    if (item >= 2)
        item = 0;
    else if (item < 0)
        item = 1;
    TitleCallee_800AAC44(sprites[menuSelection_8014F1E8], 110, 130, 200);
    menuSelection_8014F1E8 = item;
    TitleCallee_800AAC44(sprites[item], 180, 180, 240);
    MenuCallee_80147A78(MenuCallee_800AA2B4(sprites[menuSelection_8014F1E8], 0));
}

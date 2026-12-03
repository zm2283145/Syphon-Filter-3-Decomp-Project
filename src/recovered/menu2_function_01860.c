#include "sf3/recovered.h"

// SYM TitleCallee_800AAC44=0x800AAC44
// SYM MenuCallee_800AA2B4=0x800AA2B4
// SYM MenuCallee_80147A78=0x80147A78
typedef struct MenuYesNo { int32_t unknown0; int32_t unknown4; SfAddress *sprites; } MenuYesNo;
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern int32_t MenuCallee_800AA2B4(SfAddress sprite, int32_t a);
extern void MenuCallee_80147A78(int32_t value);

void MenuFunction_01860(MenuYesNo *query, int32_t yes, int32_t active)
{
    if (active) {
        if (yes) {
            TitleCallee_800AAC44(query->sprites[1], 160, 90, 90);
            TitleCallee_800AAC44(query->sprites[2], 140, 240, 140);
            MenuCallee_80147A78(MenuCallee_800AA2B4(query->sprites[2], 0));
        } else {
            TitleCallee_800AAC44(query->sprites[1], 240, 140, 140);
            TitleCallee_800AAC44(query->sprites[2], 90, 160, 90);
            MenuCallee_80147A78(MenuCallee_800AA2B4(query->sprites[1], 0));
        }
    } else {
        if (yes) {
            TitleCallee_800AAC44(query->sprites[1], 100, 60, 60);
            TitleCallee_800AAC44(query->sprites[2], 90, 160, 90);
        } else {
            TitleCallee_800AAC44(query->sprites[1], 160, 90, 90);
            TitleCallee_800AAC44(query->sprites[2], 60, 100, 60);
        }
    }
}

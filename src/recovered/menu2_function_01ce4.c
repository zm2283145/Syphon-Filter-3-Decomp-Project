#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM menuText_8014F388=0x8014F388
// SYM menuYes_8014FBA0=0x8014FBA0
// SYM MenuCallee_80147E00=0x80147E00
// SYM menuState_8012D79C=0x8012D79C
// SYM MenuCallee_80065494=0x80065494
// SYM menuModes_8014F470=0x8014F470
// SYM menuValues_80122318=0x80122318
// SYM SysPlaySong=0x8008FA58
extern int32_t menuSelection_8014F1E8;
extern void *menuText_8014F388;
extern int32_t menuYes_8014FBA0;
extern void MenuCallee_80147E00(int32_t mode);
extern SfAddress menuState_8012D79C;
extern int32_t MenuCallee_80065494(SfAddress state);
extern uint8_t menuModes_8014F470[];
extern int32_t *menuValues_80122318;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);

void MenuFunction_01CE4(void)
{
    switch (menuSelection_8014F1E8) {
    case 0:
        if (menuText_8014F388 == &menuYes_8014FBA0) {
            MenuCallee_80147E00(7);
            return;
        }
        break;
    case 1:
    case 2:
        break;
    case 666:
        if (MenuCallee_80065494(menuState_8012D79C) <= 0)
            break;
    case 4:
        MenuCallee_80147E00(menuModes_8014F470[menuSelection_8014F1E8]);
        return;
    case 3:
        if (menuValues_80122318[3] >= 2) {
            MenuCallee_80147E00(menuModes_8014F470[menuSelection_8014F1E8]);
            return;
        }
        break;
    case 5:
        return;
    default:
        return;
    }
    SysPlaySong(5, 0, 0, 0);
}
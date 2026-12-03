#include "sf3/recovered.h"

// SYM menuCount_8014F4A0=0x8014F4A0
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_8014A110=0x8014A110
// SYM menuItems_8014F778=0x8014F778
// SYM menuByte_801223E4=0x801223E4
// SYM MenuCallee_801481B0=0x801481B0
// SYM MenuCallee_80148DBC=0x80148DBC
// SYM MenuCallee_801477CC=0x801477CC
typedef struct MenuItem { int32_t type; void *text; int32_t extra; } MenuItem;
extern int32_t menuCount_8014F4A0;
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_8014A110(int32_t selection);
extern MenuItem menuItems_8014F778[];
extern uint8_t menuByte_801223E4;
extern void MenuCallee_801481B0(MenuItem *item, int32_t state, int32_t mode);
extern void MenuCallee_80148DBC(int32_t value);
extern void MenuCallee_801477CC(int32_t a, int32_t b);

void MenuFunction_03814(int32_t value)
{
    if (menuCount_8014F4A0 > 0) {
        if (!MenuCallee_8014A110(menuSelection_8014F1E8))
            MenuCallee_801481B0(&menuItems_8014F778[menuSelection_8014F1E8], menuByte_801223E4, 0);
        MenuCallee_80148DBC(value);
        if (!MenuCallee_8014A110(menuSelection_8014F1E8)) {
            MenuCallee_801481B0(&menuItems_8014F778[menuSelection_8014F1E8], menuByte_801223E4, 1);
            MenuCallee_801477CC(4, 10);
        } else {
            MenuCallee_801477CC(0, 4);
        }
    } else {
        MenuCallee_801477CC(4, 10);
    }
}

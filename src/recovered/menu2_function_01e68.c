#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_8014A110=0x8014A110
// SYM menuByte_80122388=0x80122388
// SYM MenuCallee_80148778=0x80148778
// SYM MenuCallee_80148180=0x80148180
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_8014A110(int32_t selection);
extern uint8_t menuByte_80122388;
extern void MenuCallee_80148778(void);
extern void MenuCallee_80148180(int32_t a, int32_t b, int32_t c, int32_t d);

void MenuFunction_01E68(void)
{
    int32_t status = MenuCallee_8014A110(menuSelection_8014F1E8);
    if (status != 0 && status == 2) {
        if (!menuByte_80122388)
            MenuCallee_80148778();
        else
            MenuCallee_80148180(119, 0, 0, 0);
    }
}

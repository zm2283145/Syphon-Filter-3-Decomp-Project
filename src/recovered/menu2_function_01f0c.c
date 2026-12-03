#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_80148180=0x80148180
// SYM MenuCallee_80147E00=0x80147E00
// SYM MenuFunction_014D4=0x80148020
// SYM MenuFunction_01418=0x80147FA4
extern int32_t menuSelection_8014F1E8;
extern void MenuCallee_80148180(int32_t a, int32_t b, int32_t c, void (*callback)(int32_t));
extern void MenuCallee_80147E00(int32_t value);
extern void MenuFunction_014D4(int32_t value);
extern void MenuFunction_01418(int32_t value);

void MenuFunction_01F0C(void)
{
    switch (menuSelection_8014F1E8) {
    case 0:
        MenuCallee_80148180(77, 2, 0, MenuFunction_014D4);
        break;
    case 1:
        MenuCallee_80148180(76, 2, 0, MenuFunction_01418);
        break;
    case 6:
        MenuCallee_80147E00(4);
        break;
    case 7:
        MenuCallee_80147E00(1);
        break;
    }
}

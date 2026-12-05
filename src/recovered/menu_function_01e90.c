/* SF3 retail BIN/MENU.OVL +0x1E90. Recovered from an m2c draft (bulk sweep near-miss refinement); the name is a
 * placeholder. Dispatches the current menu option: option 1 pushes menu 2 (or, with the 0x80122388 byte set, runs
 * the 0x77 callee) and option 2 runs the zero-argument callee at +0x1E50 (or the same 0x77 callee). The empty case 0
 * reproduces the retail switch decision tree. */
#include "sf2/recovered.h"

extern int32_t MenuOptionFromIndex_3858(int32_t index);
extern void iMenuPushMenu(int32_t menu);
extern void MenuCallee_1890(int32_t id, int32_t a, int32_t b, int32_t c);
extern void MenuCallee_1E50(void);
extern uint8_t title2Byte_80122388;
extern int32_t MenuGlobal_8014F6C0;
extern int32_t MenuGlobal_8014F9C4;

void MenuFunction_01E90(void)
{
    switch (MenuOptionFromIndex_3858(MenuGlobal_8014F6C0)) {
    case 0:
        break;
    case 1:
        if (title2Byte_80122388 == 0) {
            MenuGlobal_8014F9C4 = 0x13;
            iMenuPushMenu(2);
        } else {
            MenuCallee_1890(0x77, 0, 0, 0);
        }
        break;
    case 2:
        if (title2Byte_80122388 == 0) {
            MenuCallee_1E50();
        } else {
            MenuCallee_1890(0x77, 0, 0, 0);
        }
        break;
    }
}

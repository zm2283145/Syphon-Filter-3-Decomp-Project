/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU.OVL +0x21C8. Name is a guess (callback passed by MENU+0x22A8). */
#include "sf2/recovered.h"

extern uint8_t menuSelection_8014F980;
extern uint8_t menuLevelTable_8014FE08[];
extern uint8_t *menuPlayerActor_8012D79C;
extern uint8_t *menuState_80117688;
extern int32_t menuPool_80122720;
extern uint8_t MenuCallee_204C(void);
extern void MenuNative_80012918(int32_t pool, uint8_t *entry);
extern void MenuCallee_829C(void);
extern int32_t MenuCallee_2168(int32_t index);
extern void MenuNative_8006606C(uint8_t *actor, int32_t value, int32_t mode);
extern void MenuCallee_1890(int32_t message, int32_t a, int32_t b, int32_t c);

void MenuApplySelection_21C8(void)
{
    int32_t selection = menuLevelTable_8014FE08[menuSelection_8014F980 * 2 + 1];
    uint8_t *actor = menuPlayerActor_8012D79C;
    if (MenuCallee_204C()) {
        uint8_t *entry = menuState_80117688 + (selection * 44 + (0x1DCCC + SF3_PAL_MENU_DELTA_B));
        if (*(int32_t *)(entry + 40)) {
            MenuNative_80012918(menuPool_80122720, entry);
        }
        MenuCallee_829C();
        MenuNative_8006606C(actor, MenuCallee_2168(selection), 0);
    } else {
        MenuCallee_1890(72, 0, 0, 0);
    }
}

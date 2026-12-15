/* PAL adaptation of src/recovered/menu_menu_open_slots_22a8.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x22A8. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *menuState_80117688;
extern int32_t menuCurrent_8014F6C0;
extern void MenuNative_800A6998(void);
extern int32_t MenuCallee_2168(int32_t index);
extern void MenuCallee_178C(int32_t value, int32_t a, int32_t b, void (*callback)(void));
extern void MenuCallee_21C8(void);
extern uint8_t MenuCallee_204C(void);
extern void MenuCallee_0E9C(int32_t a, int32_t b);

void MenuOpenSlots_22A8(void)
{
    int32_t *slots = (int32_t *)(menuState_80117688 + (15104 + 0x28c));
    int32_t *slot = slots;
    int32_t i;
    for (i = 0; i < 40; i++, slot++) {
        if (*slot == 0) {
            MenuNative_800A6998();
        }
    }
    MenuCallee_178C(slots[MenuCallee_2168(menuCurrent_8014F6C0)], 1, 0, MenuCallee_21C8);
    if (MenuCallee_204C()) {
        MenuCallee_0E9C(3, 4);
    } else {
        MenuCallee_0E9C(4, 10);
    }
}

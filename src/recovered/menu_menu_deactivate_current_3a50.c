/* SF3 retail BIN/MENU.OVL +0x3A50. Name is a guess: deactivates the current menu entry when
 * its type is 2 or 3. */
#include "sf2/recovered.h"

extern int32_t menuCurrent_8014F6C0;
extern uint8_t menuEntries_8014FC88[];
extern uint8_t menuActivated_801223E4;
extern void MenuCallee_80148210(uint8_t *entry, int32_t value, int32_t option);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern int32_t MenuOptionFromIndex_3858(int32_t index);

int32_t MenuDeactivateCurrent_3A50(void)
{
    uint8_t *entry = menuEntries_8014FC88 + menuCurrent_8014F6C0 * 12;
    if ((uint32_t)(*(int32_t *)entry - 2) < 2) {
        MenuCallee_80148210(entry, 0, 1);
        SysPlaySong(5, 2, 0, 0);
        if (MenuOptionFromIndex_3858(menuCurrent_8014F6C0) == 0) {
            menuActivated_801223E4 = 0;
        }
        return 1;
    }
    return 0;
}


/* SF3 retail BIN/MENU.OVL +0x6618. Name is a guess: selects one of two strings depending on
 * whether the current level's 16-byte info entry is enabled (optional check callback). */
#include "sf2/recovered.h"

typedef struct MenuLevelInfo16View {
    int32_t unknown_00;
    int32_t unknown_04;
    int32_t enabled;
    int32_t (*check)(void);
} MenuLevelInfo16View;

extern int16_t menuLevel_8012E2C4;
extern MenuLevelInfo16View menuLevelInfo_80146AF8[];
extern uint8_t menuStringA_801500B0[];
extern uint8_t menuStringB_801500B4[];
extern uint8_t *menuString_8014F88C;

void MenuPickLevelString_6618(void)
{
    MenuLevelInfo16View *info = &menuLevelInfo_80146AF8[menuLevel_8012E2C4];
    uint8_t *text;
    int32_t ok;
    if (menuLevel_8012E2C4 < 19) {
        if (info->enabled) {
            ok = 1;
            if (info->check) {
                ok = info->check();
            }
        } else {
            ok = 0;
        }
        if (ok) {
            text = menuStringA_801500B0;
            goto done;
        }
    }
    text = menuStringB_801500B4;
done:
    menuString_8014F88C = text;
}

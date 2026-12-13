/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU.OVL +0x3D00. Name is a guess: plays a timed positional sound at the
 * player and re-arms its timer (+native random 2), then resumes paused audio if needed. */
#include "sf2/recovered.h"

extern uint8_t *menuState_80117688;
extern uint8_t *menuPlayerActor_8012D79C;
extern uint32_t menuTicks_801223B8;
extern void MenuCallee_8008FFC4(int32_t value);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, SfOffset4 *position);
extern int32_t MenuNative_800681E0(int32_t range);
extern uint8_t MenuCallee_80090028(void);
extern void MenuNative_800907A4(void);

void iMenuVolumeSfx(void)
{
    uint32_t *timer = (uint32_t *)(menuState_80117688 + (0x1E28C + SF3_PAL_MENU_DELTA_B));
    MenuCallee_8008FFC4(0);
    if (*timer <= menuTicks_801223B8) {
        SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
        SysPlaySong(1, 27, 0, &position);
        *timer = menuTicks_801223B8 + MenuNative_800681E0(2);
    }
    if (MenuCallee_80090028()) {
        MenuNative_800907A4();
    }
}

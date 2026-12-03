/* SF3 retail BIN/MENU.OVL +0x3E1C. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void MenuCallee_8008FFC4(int32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_8008FCD8(int32_t a, int32_t b);
extern void MenuCallee_80090408(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);

void MenuPauseAudio_3E1C(void)
{
    MenuCallee_8008FFC4(0);
    SysPauseXA(2);
    if (!MenuCallee_80090028()) {
        MenuCallee_8008FCD8(1, 27);
        MenuCallee_80090408(0, 0, 0, 0, 80);
    }
}


/* SF3 retail BIN/MENU.OVL +0x478. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void MenuCallee_8008FFC4(int32_t value);
extern void MenuCallee_8008FCD8(int32_t a, int32_t b);
extern uint8_t MenuCallee_80090028(void);
extern void MenuNative_800907A4(void);

void MenuResumeAudio_0478(void)
{
    MenuCallee_8008FFC4(1);
    MenuCallee_8008FCD8(1, 27);
    if (MenuCallee_80090028()) {
        MenuNative_800907A4();
    }
}

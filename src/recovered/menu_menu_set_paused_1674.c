/* SF3 retail BIN/MENU.OVL +0x1674. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t menuPending_80122374;
extern uint16_t menuFlags_80123666;
extern void MenuNative_8002C888(int32_t value);
extern void MenuCallee_829C(void);
extern void MenuNative_800907A4(void);
extern void MenuNative_80062D10(int32_t a, int32_t b);

void MenuSetPaused_1674(int32_t paused)
{
    if (paused) {
        MenuNative_8002C888(5);
        MenuCallee_829C();
        MenuNative_800907A4();
        MenuNative_80062D10(0, 0);
        menuFlags_80123666 &= 0xFFFE;
    } else if (menuPending_80122374) {
        MenuCallee_829C();
    }
}

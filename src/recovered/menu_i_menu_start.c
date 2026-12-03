/* SF3 retail BIN/MENU.OVL +0x81D4: iMenuStart. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round118.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iMenuStart(void)
{
    extern uint16_t MenuGlobal_80123666;
    extern SfAddress MenuGlobal_801223B8;
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t MenuGlobal_8014F6B4;
    extern int32_t MenuGlobal_8014F6B8;
    extern int32_t MenuGlobal_8014F6BC;
    extern int32_t MenuGlobal_8014FB60;
    extern int32_t MenuGlobal_8014FB64;
    extern int32_t MenuGlobal_8014FC44;
    extern int32_t MenuGlobal_8014F97C;
    extern int32_t MenuGlobal_8014F6C0;
    extern uint8_t MenuGlobal_8014F980;
    extern SfAddress MenuGlobal_8014F96C;
    extern void MenuCallee_80022BCC(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void MenuCallee_8008FFC4(int32_t value);
    int32_t minus_one;
    int32_t ten;
    SfAddress value;
    MenuGlobal_80123666 = (MenuGlobal_80123666 & ~1) | 0x80;
    MenuCallee_80022BCC(2, 0, 0, 0);
    MenuCallee_80022BCC(2, 4, 0, 0);
    MenuCallee_8008FFC4(1);
    minus_one = -1;
    value = MenuGlobal_801223B8;
    ten = 10;
    MenuGlobal_8014F6B0 = minus_one;
    MenuGlobal_8014F6B4 = minus_one;
    MenuGlobal_8014F6B8 = minus_one;
    MenuGlobal_8014F6BC = minus_one;
    MenuGlobal_8014FB60 = ten;
    MenuGlobal_8014FB64 = ten;
    MenuGlobal_8014FC44 = minus_one;
    MenuGlobal_8014F97C = 0;
    MenuGlobal_8014F6C0 = 0;
    MenuGlobal_8014F980 = 0;
    MenuGlobal_8014F96C = value;
}

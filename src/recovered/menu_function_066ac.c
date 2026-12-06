/* SF3 retail BIN/MENU.OVL +0x66AC..+0x684C: MenuFunction_066AC (236 bytes) and iInitializeOption (180 bytes), linked as one 416-byte .text that is exactly the retail allocation (iInitializeOption's former 12-byte alignment pad is gone). */
#include "sf2/recovered.h"

/* MenuFunction_066AC: cheat menu setup. */
void MenuFunction_066AC(void)
{
    struct MenuEntry { int32_t f0; int32_t f4; char **text; };
    extern int32_t gCheatInfo;
    extern uint8_t gSuperAmmo;
    extern uint8_t gDifficultyHard;
    extern struct MenuEntry menuEntries_8014FC88[];
    extern int32_t menuCount_8014F9A4;
    extern void iMenuSetOnOffItem(struct MenuEntry *item, int32_t on, int32_t a);
    extern void TextSetStringIntensity(char *s, int32_t r, int32_t g, int32_t b);
    extern void iSetTargetRect(int32_t a, int32_t b, int32_t c, int32_t d);
    struct MenuEntry *e;
    int32_t n;

    e = menuEntries_8014FC88;
    n = 0;
    if (gCheatInfo & 1) {
        n = 1;
        iMenuSetOnOffItem(e, gSuperAmmo, 0);
    }
    if (gCheatInfo & 2)
        n++;
    if (gCheatInfo & 4)
        n++;
    if (gDifficultyHard) {
        e = &menuEntries_8014FC88[menuCount_8014F9A4 - 1];
        TextSetStringIntensity(*e->text, 160, 90, 90);
    }
    menuCount_8014F9A4 = n;
    if (n == 0)
        iSetTargetRect(0, 0, 0, 0);
}

/* SF3 retail BIN/MENU.OVL +0x6798: iInitializeOption. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round105.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
/* SF3 offset 0x6C74 replaces SF2 0x5F9C. */

void iInitializeOption(void)
{
    extern uint32_t MenuGlobal_8014F6C4;
    extern SfAddress MenuGlobal_80117688;
    extern uint8_t MenuGlobal_8014F830;
    extern int32_t MenuCallee_8008F4F4(int32_t index);
    extern void MenuCallee_8014833C(uint8_t *entry, int32_t id, int32_t size, int32_t value);
    extern int32_t MenuCallee_8008F4A0(void);
    extern void MenuCallee_80148210(uint8_t *destination, uint8_t value, int32_t option);
    int32_t index = 0;
    int32_t id = -0x2A;
    int32_t offset = 0;
    MenuGlobal_8014F6C4 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80117688 + 0x6C74);
        int32_t value = MenuCallee_8008F4F4(index++);
        MenuCallee_8014833C(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_80148210(&MenuGlobal_8014F830, MenuCallee_8008F4A0(), 0);
}

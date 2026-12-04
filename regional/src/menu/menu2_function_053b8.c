/* PAL builds: the same routine as src/recovered/menu2_function_053b8.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_80025EAC=0x80025EAC
// SYM MenuCallee_80025FE4=0x80025FE4
// SYM MenuCallee_800F4098=0x800F4098
// SYM MenuCallee_80025F10=0x80025F10
// SYM MenuCallee_8014BC70=0x8014BC70
typedef struct MenuSprite44 {
    int32_t unknown0;
    int16_t x;
    int16_t unknown6;
    int16_t y;
    int16_t unknown10;
    int16_t z;
    int16_t unknown14;
    int32_t unknown16[5];
    int32_t mode;
    int32_t unknown40;
} MenuSprite44;
extern SfAddress menuBase_80117688;
extern void MenuCallee_80025EAC(int32_t *work, SfAddress base);
extern void MenuCallee_80025FE4(int32_t *work, MenuSprite44 *sprite, int32_t a, int32_t b, int32_t c, int32_t d);
extern void MenuCallee_800F4098(int32_t a);
extern void MenuCallee_80025F10(int32_t *work);
extern void MenuCallee_8014BC70(int32_t a);

void MenuFunction_053B8(int32_t index)
{
    int32_t work[12];
    MenuSprite44 *sprite;
    SfAddress base = menuBase_80117688;

    work[0] = base + (27764 + SF3_PAL_MENU_DELTA_B);
    sprite = (MenuSprite44 *)((uint8_t *)(uintptr_t)base + (index * 88 + (0x1DC74 + SF3_PAL_MENU_DELTA_B)));
    MenuCallee_80025EAC(work, base);
    MenuCallee_80025FE4(work, sprite, 0, 0, 0, 0);
    sprite[0].mode = 6;
    sprite[1] = sprite[0];
    sprite[0].y = 256;
    sprite[1].z += 2;
    sprite[1].x += 256;
    sprite[1].y -= 256;
    MenuCallee_800F4098(0);
    MenuCallee_80025F10(work);
    MenuCallee_8014BC70(1);
}

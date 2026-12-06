/* SF3 MENU2 +0x23A0: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_02214) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014AF00->D_8014F484, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuGlobal_8014AC3C->MenuGlobal_8014F1E4, func_8014A67C->func_8014EC28. */
#include "sf2/recovered.h"

/* MenuFunction_023A0: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void MenuFunction_023A0(int32_t n)
{
    struct MenuItem { int32_t a; int32_t b; int32_t *c; };
    struct MenuMode { struct MenuItem *items; int32_t pad[7]; };
    extern int32_t mMenuMode;
    extern struct MenuMode D_8014F484[];
    extern int32_t MenuGlobal_8014F1D8;
    extern int32_t MenuGlobal_8014F1E4;
    extern void func_8014EC28(int32_t);
    struct MenuItem *items = D_8014F484[mMenuMode].items;
    int32_t cnt;
    int32_t i;

    for (i = n; i >= 0; i--)
        if (*items[i].c != -1)
            break;
    cnt = i + 1;
    for (; i >= 0; i--)
        *items[i].c = -1;
    TextRemoveWindowNow(MenuGlobal_8014F1D8);
    TextRemoveWindowNow(MenuGlobal_8014F1E4);
    func_8014EC28(cnt);
}

/* iChangeGeneric: SF3 retail BIN/MENU2.OVL +0x246C (436 bytes). Name from the SF2 SYPHON.MAP order
 * (iExecuteCentering, iHandleOffScreen, iChangeGeneric, iChangeMain): the SF2 MAP gives
 * iHandleOffScreen 204 and iChangeGeneric 436 bytes, the same extents as MenuFunction_023A0 (+0x23A0) and this
 * routine. Own reconstruction of the re-split tail of the old merged range; grouped in this source
 * so the emitted .text (204 + 436 = 640 bytes) is exactly the retail allocation.
 * Generic menu item change: dims the current item, wraps the new index, plays the move sound and
 * highlights the new item (or hands an off-screen item to MenuFunction_023A0 (+0x23A0)). */
typedef struct {
    int32_t value;
    SfAddress text;
    SfAddress *strings;
} MenuEntry12;

typedef struct {
    int32_t count;
    MenuEntry12 *entries;
    uint8_t unknown_08[16];
    void (*change)(int32_t item);
    uint8_t unknown_1C[4];
} MenuMode32;

void iChangeGeneric(int32_t item)
{
    extern int32_t mMenuMode;
    extern MenuMode32 mMenuModes[];
    extern int32_t mCurItem;
    extern uint32_t mMenuChangeTime;
    extern void iDrawInstructions(int32_t first, int32_t second);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    extern void MenuFunction_023A0(int32_t item);
    MenuMode32 *mode = &mMenuModes[mMenuMode];
    MenuEntry12 *entry;

    if (mode->change == iChangeGeneric) {
        iDrawInstructions(0, 4);
    }
    if (gSystemTick[0] >= mMenuChangeTime && mCurItem < mode->count) {
        MenuEntry12 *cur = &mode->entries[mCurItem];
        if (cur->strings[0] != (SfAddress)-1) {
            TextSetStringIntensity(cur->strings[0], 110, 130, 200);
        }
    }
    if (item == 127) {
        return;
    }
    if (item < 0) {
        item = mode->count - 1;
    } else if (item >= mode->count) {
        item = 0;
    }
    if (mCurItem != item) {
        SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
    if (gSystemTick[0] >= mMenuChangeTime) {
        entry = &mode->entries[item];
        if (entry->strings[0] != (SfAddress)-1) {
            iSetStandardTargetRect(TextStringRect(entry->strings[0], 0));
            TextSetStringIntensity(entry->strings[0], 180, 180, 240);
        } else {
            MenuFunction_023A0(item);
        }
    }
}

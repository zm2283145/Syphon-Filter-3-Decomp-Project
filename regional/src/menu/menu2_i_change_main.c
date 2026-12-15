/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU2.OVL +0x2620: iChangeMain (684 bytes). Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (iChangeMain, SF2 branch claude/sf2-match-ovl 87b658e). MENU2: five items, item 3 is the briefing, the weapons item test is against 666 (no weapons item in MENU2); polygons at MenuGlobal+0x69D0 (SF2 +0x5CF8). Renamed labels: D_8014AEEC->D_8014F470, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuGlobal_8014AC3C->MenuGlobal_8014F1E4, iSetTargetRect->iSetSelection. */
/* iChangeMain: Main menu item change: wraps the requested item (0..5), shows the instruction line for it (short help for the map, briefing and items that are unavailable: no second briefing page or no weapons), calls the previous item's link leave callback, un-highlights the old entry and its four polygons, switches mCurItem, drops the item windows, then highlights the new entry and its polygons and moves the target rectangle. */
void iChangeMain(int32_t item)
{
    struct MenuItem { int32_t unk0; int32_t unk4; int32_t *text; };
    struct MenuMode { int32_t unk0; int32_t unk4; void (*select)(void); int32_t unkC; int32_t unk10; void (*leave)(int32_t mode); void (*change)(int32_t item); int32_t unk1C; };
    struct Poly { int32_t unk0; int32_t unk4; int32_t unk8; uint32_t rgbc; int32_t unk10; int32_t unk14; };
    extern int32_t mCurItem;
    extern uint8_t D_8014F470[];
    extern struct MenuMode mMenuModes[];
    extern struct MenuItem mMainMenuEntries[];
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F1D8;
    extern int32_t MenuGlobal_8014F1E4;
    extern uint32_t mMenuChangeTime;
    extern uint8_t *gBriefings;
    extern uint8_t **gPlayerInfo;

    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void TextSetWindowJustification(uint32_t index, int32_t justification);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iSetSelection(int32_t x, int32_t y, int32_t w, int32_t h);
    struct Poly *poly;
    int32_t i;
    uint32_t color;

    if (item < 0)
        item = 4;
    else if ((uint32_t)item > 4)
        item = 0;
    if (item == 1 || item == 2 || item == 0 || (item == 3 && *(int32_t *)(gBriefings + 0xc) < 2)
        || (item == 666 && !WeaponNumAvailable((uint8_t *)gPlayerInfo)))
        iDrawInstructions(6, 10);
    else if (item == 3)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(0, 6);
    if (item != mCurItem) {
        if (mMenuModes[D_8014F470[mCurItem]].leave)
            mMenuModes[D_8014F470[mCurItem]].leave(D_8014F470[item]);
        TextSetStringIntensity(mMainMenuEntries[mCurItem].text[0], 0x6e, 0x82, 0xc8);
        color = 0x40c8826e;
    poly = (struct Poly *)(MenuGlobal_80117688 + (0x69d0 + SF3_PAL_MENU_DELTA_B)) + mCurItem * 4;
        for (i = 3; i >= 0; i--)
            poly[i].rgbc = color;
        mCurItem = item;
        TextRemoveWindow(MenuGlobal_8014F1D8);
        TextRemoveWindow(MenuGlobal_8014F1E4);
        mMenuChangeTime = gSystemTick[0] + 10;
    }
    if (mCurItem == 0)
        TextSetWindowJustification(MenuGlobal_8014F1D8, 0);
    else
        TextSetWindowJustification(MenuGlobal_8014F1D8, -1);
    TextSetStringIntensity(mMainMenuEntries[mCurItem].text[0], 0xb4, 0xb4, 0xf0);
    color = 0x40f0b4b4;
    poly = (struct Poly *)(MenuGlobal_80117688 + (0x69d0 + SF3_PAL_MENU_DELTA_B)) + mCurItem * 4;
    for (i = 3; i >= 0; i--)
        poly[i].rgbc = color;
    SysPlaySong(5, 2, 0, 0);
    iSetSelection(PAL_MENU_X, (mCurItem << 4) | 10, PAL_MENU_WIDTH, 0xb);
}

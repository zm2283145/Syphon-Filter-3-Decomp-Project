/* SF3 retail BIN/MENU2.OVL +0x3990..+0x3C40: MenuFunction_036E4 (152 bytes) and iMenuSetOption (536 bytes), linked as one 688-byte .text that is exactly the retail allocation (MenuFunction_036E4's former 8-byte alignment pad is gone). */
#include "sf2/recovered.h"

int32_t MenuFunction_036E4(void)
{
    extern int32_t menuSelection_8014AC40;
    extern uint8_t menuItems_8014B1F8[];
    extern uint8_t menuEnabled_8011F694;
    extern void MenuCallee_801437B4(uint8_t *item, int32_t state, int32_t mode);
    extern void InitCallee_8008D21C(int32_t sound, int32_t value, int32_t a, int32_t b);
    extern int32_t MenuCallee_801455E0(int32_t selection);
    int32_t selection = menuSelection_8014AC40;
    uint8_t *item = menuItems_8014B1F8 + selection * 12;
    int32_t type = *(int32_t *)item;
    if (type == 2 || type == 3) {
        int32_t status;
        MenuCallee_801437B4(item, 0, 1);
        InitCallee_8008D21C(5, 2, 0, 0);
        status = MenuCallee_801455E0(menuSelection_8014AC40);
        if (status == 0) {
            menuEnabled_8011F694 = 0;
        }
        return 1;
    }
    return 0;
}

/* iMenuSetOption (MENU2 copy; SF2 twin iMenuSetOption): sound options item handler. Renamed labels: MenuFunction_03AB4->MenuFunction_03D5C, MenuGlobal_80114920->MenuGlobal_80117688, iMenuSetOnOffItem->MenuFunction_01860, iMenuVolumeSfx->MenuFunction_03C40. */
/* iMenuSetOption: Sound options item handler: deselects the current volume slider (restoring the music excite level) or redraws the stereo on/off item, runs the generic item change, shows the matching instruction line, then selects the new slider and plays its preview (sfx, music or XA) or redraws the stereo item. */
void iMenuSetOption(int32_t button)
{
    struct MenuItem { int32_t unk0; int32_t unk4; void *text; };
    extern int32_t mCurItem;
    extern struct MenuItem mOptionMenuEntries[];
    extern uint8_t *MenuGlobal_80117688;
    extern void MenuFunction_01860(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void iMenuSelectSlider(uint8_t *slider, int32_t selected);
    extern void MenuFunction_00458(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    extern void MenuFunction_03C40(void);
    extern void MenuFunction_03A6C(void);
    extern void MenuFunction_03D5C(void);
    auto inline uint8_t *MenuSliders(void);
    inline uint8_t *MenuSliders(void)
    {
        return MenuGlobal_80117688 + 0x6c74;
    }
    struct MenuItem *item = &mOptionMenuEntries[mCurItem];

    switch (mCurItem) {
    case 2:
    case 3:
    case 4:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 2) * 112], 0);
        if (snd_GetGlobalExcite() < 10)
            SysSetMusicExciteLevel(10);
        MenuFunction_00458();
        break;
    case 5:
        MenuFunction_01860(item, (uint8_t)SysSoundGetStereoFlag(), 0);
        break;
    }
    iChangeGeneric(button);
    if (button == 127)
        return;
    if (mCurItem < 2 || mCurItem >= 6)
        iDrawInstructions(0, 4);
    else
        iDrawInstructions(4, 10);
    item = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 2:
    case 3:
    case 4:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 2) * 112], 1);
        switch (mCurItem) {
        case 2:
            MenuFunction_03C40();
            break;
        case 3:
            MenuFunction_03A6C();
            break;
        case 4:
            MenuFunction_03D5C();
            break;
        }
        break;
    case 5:
        MenuFunction_01860(item, (uint8_t)SysSoundGetStereoFlag(), 1);
        break;
    }
}

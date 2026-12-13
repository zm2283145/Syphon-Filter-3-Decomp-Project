/* PAL member of src/recovered/menu2_i_menu_set_option.c; original US notes below. */
#include "sf2/recovered.h"

/* iMenuSetOption (MENU2 copy; SF2 twin iMenuSetOption): sound options item handler. Renamed labels: MenuFunction_03AB4->MenuFunction_03D5C, MenuGlobal_80114920->MenuGlobal_80117688, iMenuSetOnOffItem->MenuFunction_01860. */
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
    extern void iMenuVolumeSfx(void);
    extern void MenuFunction_03A6C(void);
    extern void MenuFunction_03D5C(void);
    auto inline uint8_t *MenuSliders(void);
    inline uint8_t *MenuSliders(void)
    {
        return MenuGlobal_80117688 + (0x6c74 + SF3_PAL_MENU_DELTA_B);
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
            iMenuVolumeSfx();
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

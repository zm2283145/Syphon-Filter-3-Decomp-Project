/* SF3 retail BIN/MENU.OVL +0x3A50..+0x3D00: MenuDeactivateCurrent_3A50 (152 bytes) and iMenuSetOption (536 bytes), linked as one 688-byte .text that is exactly the retail allocation (MenuDeactivateCurrent_3A50's former 8-byte alignment pad is gone). */
#include "sf2/recovered.h"

extern int32_t menuCurrent_8014F6C0;
extern uint8_t menuEntries_8014FC88[];
extern uint8_t menuActivated_801223E4;
extern void MenuCallee_80148210(uint8_t *entry, int32_t value, int32_t option);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern int32_t MenuOptionFromIndex_3858(int32_t index);

int32_t MenuDeactivateCurrent_3A50(void)
{
    uint8_t *entry = menuEntries_8014FC88 + menuCurrent_8014F6C0 * 12;
    if ((uint32_t)(*(int32_t *)entry - 2) < 2) {
        MenuCallee_80148210(entry, 0, 1);
        SysPlaySong(5, 2, 0, 0);
        if (MenuOptionFromIndex_3858(menuCurrent_8014F6C0) == 0) {
            menuActivated_801223E4 = 0;
        }
        return 1;
    }
    return 0;
}

/* iMenuSetOption (SF2 twin): sound options item handler - deselects the current volume slider or redraws the stereo item, runs the generic item change and instruction line, then selects the new slider and plays its preview or redraws the stereo item. Renamed labels: MenuFunction_03AB4->MenuPauseAudio_3E1C, MenuGlobal_80114920->MenuGlobal_80117688, iMenuVolumeSfx->MenuTimedAmbientSound_3D00. */
/* iMenuSetOption: Sound options item handler: deselects the current volume slider (restoring the music excite level) or redraws the stereo on/off item, runs the generic item change, shows the matching instruction line, then selects the new slider and plays its preview (sfx, music or XA) or redraws the stereo item. */
void iMenuSetOption(int32_t button)
{
    struct MenuItem { int32_t unk0; int32_t unk4; void *text; };
    extern int32_t mCurItem;
    extern struct MenuItem mOptionMenuEntries[];
    extern uint8_t *MenuGlobal_80117688;
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void iMenuSelectSlider(uint8_t *slider, int32_t selected);
    extern void MenuFunction_00458(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    extern void MenuTimedAmbientSound_3D00(void);
    extern void MenuFunction_03A6C(void);
    extern void MenuPauseAudio_3E1C(void);
    auto inline uint8_t *MenuSliders(void);
    inline uint8_t *MenuSliders(void)
    {
        return MenuGlobal_80117688 + 0x6c74;
    }
    struct MenuItem *item = &mOptionMenuEntries[mCurItem];

    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 0);
        if (snd_GetGlobalExcite() < 10)
            SysSetMusicExciteLevel(10);
        MenuFunction_00458();
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 0);
        break;
    }
    iChangeGeneric(button);
    if (button == 127)
        return;
    if (mCurItem < 4 || mCurItem >= 8)
        iDrawInstructions(0, 4);
    else
        iDrawInstructions(4, 10);
    item = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 1);
        switch (mCurItem) {
        case 4:
            MenuTimedAmbientSound_3D00();
            break;
        case 5:
            MenuFunction_03A6C();
            break;
        case 6:
            MenuPauseAudio_3E1C();
            break;
        }
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 1);
        break;
    }
}

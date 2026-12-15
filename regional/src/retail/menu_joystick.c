/* PAL adaptation of src/recovered/menu_i_menu_text_finally_here.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x712C..+0x829C: iMenuJoystickHandle (2,920 bytes), iMenuTextFinallyHere (396), iMenuAllocate (948) and iMenuStart (200), linked as one 4,464-byte .text that is exactly the retail allocation. iMenuJoystickHandle is ported from the SF2 reconstruction (src/recovered/overlay_claude_co1.c, SF2 branch claude/sf2-match-ovl a9e5897, MIT); iMenuTextFinallyHere/iMenuAllocate from SF2 src/recovered/overlay_menu_ovlb7.c and iMenuStart from SF2 src/recovered/overlay_menu_round118.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT). SF3 copies 776 words from interface offset 0x6C74, sets up 120 strings, places the font at 0x3BA0 and asks query text 76 (SF2: 700, 0x5F9C, 118, 0x3288 and 75). iMenuAllocate is named by its MENU.OVL file offset; it allocates the menu work area, streams the menu HOG block with iMenuTextFinallyHere as the completion callback, and builds the text windows, frame lines and plasma. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_claude_co1.c (iMenuJoystickHandle, SF2 branch claude/sf2-match-ovl a9e5897). MENU variant: the cheat sequences are only checked with the sound settings at their cheat-entry values (master volume 0 == 127, volume 1 < 2, mono); a hit restores the saved stereo flag and volumes and leaves through iMenuStop. iMenuJoystickHandle: menu joystick handler (pad polling with unplug/replug handling, edge detection, direction dispatch to the mode callbacks, key repeat and the cheat key sequences). Renamed labels: D_8014B0C8->D_8014FB50, D_8014B110->D_8014FB9C, D_8014B114->D_8014FBA0, D_8014B118->D_8014FBA4, D_8014B11A->D_8014FBA6, D_8014B11C->D_8014FBA8, D_8014B11E->D_8014FBAA, D_8014B120->D_8014FBAC, MenuCallee_801434C8->iMenuPopMenu, MenuFunction_03648->MenuActivateCurrent_39B8, MenuFunction_036E4->MenuDeactivateCurrent_3A50, MenuGlobal_8014AEF8->MenuGlobal_8014F980, func_801461A8->func_8014ACFC, iChangeQuery_menu->iChangeQuery, MenuCallee_8014A1AC->iMenuStop, D_8014B0BC->D_8014FB44. */
/* iMenuJoystickHandle: Menu joystick handler: polls pad 0 (and pad 4 in multiplayer) through EGSDeviceControllerRead, handling unplug/replug, edge-detects new presses against the previous buttons, maps START/SELECT to the menu exit, turns d-pad presses into a direction (1 left, 2 right, 3 up, 4 down), dispatches them to the current menu mode's change callback and per-mode handlers (options, query, screen centering, controller page), confirms through the mode's select callback, runs the key-repeat timers and checks the three cheat key sequences. */
void iMenuJoystickHandle(void)
{
    #define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        uint32_t *b_ = p_; \
        uint32_t t_ = (uint32_t)p_ & 3; \
        int32_t i_ = (idx); \
        int32_t w_; \
        uint32_t m_; \
        if (t_) { \
            i_ += t_ << 3; \
            b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        w_ = i_ >> 5; \
        m_ = 1 << (i_ & 0x1f); \
        (b_[w_] & m_); \
    })
    struct Pad { uint8_t status; uint8_t pad1[3]; uint16_t buttons; };
    struct MenuMode { int32_t unk0; int32_t unk4; void (*select)(void); int32_t unkC; int32_t unk10; int32_t unk14; void (*change)(int32_t item); int32_t unk1C; };
    struct Cheat { uint8_t mode; uint8_t item; uint16_t buttons; };
    extern uint32_t mMenuChangeTime;
    extern uint8_t gMultiPlayerFlag;
    extern int32_t D_8014FBA0;
    extern uint16_t D_8014FBA4;
    extern uint16_t D_8014FBA6;
    extern uint16_t D_8014FBA8;
    extern uint16_t D_8014FBAA;
    extern uint16_t D_8014FBAC;
    extern int32_t D_8014FB9C;
    extern uint8_t MenuGlobal_8014F980;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct MenuMode mMenuModes[];
    extern int16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern struct Cheat D_8014FB44[];
    extern uint32_t D_8014FB50[];
    extern uint32_t gCheatInfo;
    extern int32_t SysSoundGetMasterVolume(uint32_t index);
    extern int32_t SysSoundGetStereoFlag(void);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void SysSoundSetMasterVolume(int32_t index, int32_t volume);
    extern int16_t D_8014F6CC, D_8014F6CE, palSavedVolume2, D_8014F6D0;
    extern int32_t D_8014FBB0;
    extern void EGSDeviceControllerRead(struct Pad **pad, int32_t port);
    extern void MenuFunction_06F4C(int32_t port);
    extern void iMenuStop(void);
    extern void iMenuPopMenu(void);
    extern int32_t MenuActivateCurrent_39B8(void);
    extern int32_t MenuDeactivateCurrent_3A50(void);
    extern int32_t iMenuOptionChange(int32_t delta);
    extern void iChangeQuery(int32_t item);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iExecuteMain(void);
    extern void iMenuSetMenu(int32_t menu);
    extern void func_8014ACFC(uint16_t pressed);
    extern void iChangeBriefing(int32_t item);
    struct Pad *pad;
    uint16_t pressed;
    int32_t dir = 0;
    uint16_t buttons = 0;
    int32_t handled;
    struct MenuMode *mode;
    uint32_t i;
    struct Cheat *cheat;

    if (gSystemTick[0] < mMenuChangeTime)
        return;
    if (gMultiPlayerFlag) {
        EGSDeviceControllerRead(&pad, 4);
        if (pad->status == 0xff) {
            if (D_8014FBA0 == 0)
                MenuFunction_06F4C(1);
            D_8014FBA0 |= 2;
        } else if (D_8014FBA0 & 2) {
            if (pad->buttons != 0) {
                D_8014FBA0 &= ~2;
                if (D_8014FBA0 == 0)
                    goto restart;
                MenuFunction_06F4C(0);
            }
        } else
            buttons = pad->buttons;
    }
    EGSDeviceControllerRead(&pad, 0);
    if (pad->status == 0xff) {
        if (D_8014FBA0 == 0)
            MenuFunction_06F4C(0);
        D_8014FBA0 |= 1;
    } else if (D_8014FBA0 & 1) {
        if (pad->buttons != 0) {
            D_8014FBA0 &= ~1;
            if (D_8014FBA0 == 0)
                goto restart;
            MenuFunction_06F4C(1);
        }
    }
    if (D_8014FBA0 != 0)
        return;
    buttons |= pad->buttons;
    if (gSystemTick[0] == mMenuChangeTime) {
        D_8014FBA4 = buttons;
        return;
    }
    if (!(D_8014FBA4 & buttons))
        pressed = buttons & ~D_8014FBA4;
    else
        pressed = 0;
    if (BIT_ARRAY_TEST(&pressed, 11) || (BIT_ARRAY_TEST(&pressed, 4) && !MenuGlobal_8014F980)) {
restart:
        iMenuStop();
        return;
    }
    if (BIT_ARRAY_TEST(&pressed, 14))
        dir = 4;
    if (BIT_ARRAY_TEST(&pressed, 12)) {
        if (dir == 4)
            dir = 0;
        else
            dir = 3;
    }
    if (dir == 0) {
        if (BIT_ARRAY_TEST(&pressed, 15))
            dir = 1;
        if (BIT_ARRAY_TEST(&pressed, 13)) {
            if (dir == 1)
                dir = 0;
            else
                dir = 2;
        }
    }
    if (pressed != 0) {
        handled = 0;
        if (mMenuMode == 10 && (dir == 3 || dir == 4))
            iMenuPopMenu();
        mode = &mMenuModes[mMenuMode];
        if (mode->change) {
            if (dir == 4)
                mode->change(mCurItem + 1);
            if (dir == 3)
                mode->change(mCurItem - 1);
        }
        switch (mMenuMode) {
        case 1:
            if (dir == 2)
                handled = MenuActivateCurrent_39B8();
            if (dir == 1)
                handled = MenuDeactivateCurrent_3A50();
            break;
        case 3:
            if (dir == 2)
                handled = iMenuOptionChange(D_8014FBAC);
            if (dir == 1)
                handled = iMenuOptionChange(-D_8014FBAC);
            break;
        case 5:
            if (dir == 2)
                iChangeQuery(mCurItem + 1);
            if (dir == 1)
                iChangeQuery(mCurItem - 1);
            handled = 1;
            break;
        case 11:
            switch (dir) {
            case 0:
                break;
            case 3:
                if (gScreenOffset[1] >= -15) {
                    gScreenOffset[1]--;
                    POSITION[1]--;
                }
                break;
            case 4:
                if (gScreenOffset[1] < 16) {
                    gScreenOffset[1]++;
                    POSITION[1]++;
                }
                break;
            case 1:
                if (gScreenOffset[0] >= -15) {
                    gScreenOffset[0]--;
                    POSITION[0]--;
                }
                break;
            case 2:
                if (gScreenOffset[0] < 16) {
                    gScreenOffset[0]++;
                    POSITION[0]++;
                }
                break;
            }
            if (dir)
                SysPlaySong(5, 2, 0, 0);
        case 4:
        case 7:
        case 10:
        case 13:
            handled = 1;
            break;
        }
        if (!handled) {
            if (mMenuMode == 0) {
                if (dir == 1)
                    iExecuteMain();
            } else if (dir == 2) {
                while (MenuGlobal_8014F980)
                    iMenuPopMenu();
                if (mMenuMode != 0)
                    iMenuSetMenu(0);
            }
        }
        D_8014FBA6 = 0;
        if (mMenuMode == 4)
            func_8014ACFC(pressed);
        else if (dir == 0) {
            if (BIT_ARRAY_TEST(&pressed, 4)) {
                if (mMenuMode == 10)
                    iChangeBriefing(mCurItem - 1);
                else
                    iMenuPopMenu();
            } else if (mode->select && BIT_ARRAY_TEST(&pressed, 6)) {
                buttons |= 0x800;
                mode->select();
            }
        }
    }
    if (buttons & 0xf000) {
        if (D_8014FBA4 != 0 || D_8014FB9C == dir) {
            D_8014FBA4 = buttons;
            if (D_8014FBAA < ++D_8014FBA6) {
                D_8014FBA6 = 0;
                if (mMenuMode == 3 && mCurItem >= 4 && mCurItem < 7)
                    D_8014FBA8++;
                D_8014FBA4 &= 0xfff;
            }
            if (D_8014FBA8 >= 5) {
                if (D_8014FBAA != 0) {
                    D_8014FBA8 = 0;
                    D_8014FBAA--;
                } else
                    D_8014FBAC = (D_8014FBA8 >> 4) + 2;
            }
        } else {
            D_8014FBA4 = buttons;
            D_8014FBA6 = 0;
            D_8014FBA8 = 0;
            D_8014FBAC = 1;
            D_8014FB9C = dir;
            if (mMenuMode == 11)
                D_8014FBAA = 1;
            else if (dir == 1 || dir == 2) {
                if (mMenuMode == 3 && mCurItem >= 4 && mCurItem < 7)
                    D_8014FBAA = 1;
                else
                    D_8014FBAA = 0xffff;
            } else
                D_8014FBAA = 6;
        }
    } else {
        D_8014FBA4 = buttons;
        D_8014FB9C = 0;
        D_8014FBA8 = 0;
    }
    if (SysSoundGetMasterVolume(0) <= SysSoundGetMasterVolume(1) &&
        SysSoundGetMasterVolume(1) <= SysSoundGetMasterVolume(2) &&
        SysSoundGetMasterVolume(2) <= 64 && !(uint8_t)SysSoundGetStereoFlag()) {
        D_8014FBB0++;
        for (i = 0; i < 3; i++) {
            cheat = &D_8014FB44[i];
            if (mMenuMode == cheat->mode && mCurItem == cheat->item && buttons == cheat->buttons) {
                SysPlaySong(5, 1, 0, 0);
                gCheatInfo |= D_8014FB50[i];
                SysSoundSetStereoFlag(D_8014F6D0);
                SysSoundSetMasterVolume(0, D_8014F6CC);
                SysSoundSetMasterVolume(1, D_8014F6CE);
                SysSoundSetMasterVolume(2, palSavedVolume2);
                iMenuStop();
                return;
            }
        }
        if (!(D_8014FBB0 & 0x1f))
            SysPlaySong(5, 0, 0, 0);
    }
}

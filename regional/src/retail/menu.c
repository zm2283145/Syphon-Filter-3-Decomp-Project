/* SF3 unit: menu_i_menu_text_finally_here | iMenuTextFinallyHere */
/* PAL adaptation of src/recovered/menu_i_menu_text_finally_here.c. Address notes refer to the US source. */
#include "sf2/recovered.h"

void iMenuTextFinallyHere(void)
{
    struct SF2Font16 {
        uint32_t word[4];
    };
    extern uint8_t gInterface[];
    extern char *mMenuStringTable[];
    extern int32_t mMainMenuWindow;
    extern struct SF2MenuEntry12 {
        int32_t value;
        char **text;
        int32_t *string;
    } mMainMenuEntries[];
    extern uint8_t gMultiPlayerFlag;
    extern int32_t mMenuMode;
    extern uint32_t mMenuChangeTime;
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    extern void iMenuSetupTextPointers(int32_t count, char **table, uint8_t *base);
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern void TextSetStringSpeed(int32_t string, int32_t speed);
    extern void iMenuStop(void);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern void iMenuAbortGame(void);
    extern void iChangeMain(int32_t item);
    extern int32_t TextStringLength(int32_t string, int32_t on);
    uint8_t *base = (uint8_t *)*(SfAddress *)(gInterface + 0x21c);
    struct SF2Font16 *font = (struct SF2Font16 *)(base + (0x3ba0 + 0x28c));
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + (0x6c74 + SF3_PAL_MENU_DELTA_B), 801);
    iMenuSetupTextPointers(120, mMenuStringTable, base);
    entry = mMainMenuEntries;
    for (i = 0; i < 6; i++, entry++) {
        *entry->string = TextAddString(mMainMenuWindow, *entry->text, -1, font);
        if (*entry->string == -1) {
            iMenuStop();
            break;
        }
        TextSetStringSpeed(*entry->string, 2048);
        font += TextStringLength(*entry->string, 1);
    }
    if (gMultiPlayerFlag) {
        mMenuMode = 5;
        iMenuQuery(76, 2, 0, iMenuAbortGame);
    } else {
        mSelectionRect.current[0] = 4160;
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}

/* SF3 unit: menu_joystick | iMenuJoystickHandle */
#include "sf3/menu_peer_names.h"
#include "sf3/menu_names.h"
/* PAL adaptation of src/recovered/menu_i_menu_text_finally_here.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x712C..+0x829C: iMenuJoystickHandle (2,920 bytes), iMenuTextFinallyHere (396), iMenuAllocate (948) and iMenuStart (200), linked as one 4,464-byte .text that is exactly the retail allocation. iMenuJoystickHandle is ported from the SF2 reconstruction (src/recovered/overlay_claude_co1.c, SF2 branch claude/sf2-match-ovl a9e5897, MIT); iMenuTextFinallyHere/iMenuAllocate from SF2 src/recovered/overlay_menu_ovlb7.c and iMenuStart from SF2 src/recovered/overlay_menu_round118.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT). SF3 copies 776 words from interface offset 0x6C74, sets up 120 strings, places the font at 0x3BA0 and asks query text 76 (SF2: 700, 0x5F9C, 118, 0x3288 and 75). iMenuAllocate is named by its MENU.OVL file offset; it allocates the menu work area, streams the menu HOG block with iMenuTextFinallyHere as the completion callback, and builds the text windows, frame lines and plasma. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_claude_co1.c (iMenuJoystickHandle, SF2 branch claude/sf2-match-ovl a9e5897). MENU variant: the cheat sequences are only checked with the sound settings at their cheat-entry values (master volume 0 == 127, volume 1 < 2, mono); a hit restores the saved stereo flag and volumes and leaves through iMenuStop. iMenuJoystickHandle: menu joystick handler (pad polling with unplug/replug handling, edge detection, direction dispatch to the mode callbacks, key repeat and the cheat key sequences). Renamed labels: D_8014B0C8->D_8014FB50, D_8014B110->D_8014FB9C, D_8014B114->D_8014FBA0, D_8014B118->D_8014FBA4, D_8014B11A->D_8014FBA6, D_8014B11C->D_8014FBA8, D_8014B11E->D_8014FBAA, D_8014B120->D_8014FBAC, MenuCallee_801434C8->iMenuPopMenu, MenuFunction_03648->iMenuCheatRight, MenuFunction_036E4->iMenuCheatLeft, MenuGlobal_8014AEF8->MenuGlobal_8014F980, func_801461A8->func_8014ACFC, iChangeQuery_menu->iChangeQuery, MenuCallee_8014A1AC->iMenuStop, D_8014B0BC->D_8014FB44. */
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
    extern void iMenuQueryJoystickMissing(int32_t port);
    extern void iMenuStop(void);
    extern void iMenuPopMenu(void);
    extern int32_t iMenuCheatRight(void);
    extern int32_t iMenuCheatLeft(void);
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
                iMenuQueryJoystickMissing(1);
            D_8014FBA0 |= 2;
        } else if (D_8014FBA0 & 2) {
            if (pad->buttons != 0) {
                D_8014FBA0 &= ~2;
                if (D_8014FBA0 == 0)
                    goto restart;
                iMenuQueryJoystickMissing(0);
            }
        } else
            buttons = pad->buttons;
    }
    EGSDeviceControllerRead(&pad, 0);
    if (pad->status == 0xff) {
        if (D_8014FBA0 == 0)
            iMenuQueryJoystickMissing(0);
        D_8014FBA0 |= 1;
    } else if (D_8014FBA0 & 1) {
        if (pad->buttons != 0) {
            D_8014FBA0 &= ~1;
            if (D_8014FBA0 == 0)
                goto restart;
            iMenuQueryJoystickMissing(1);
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
                handled = iMenuCheatRight();
            if (dir == 1)
                handled = iMenuCheatLeft();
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

/* SF3 unit: menu_menu_execute | MenuExecute */
/* PAL adaptation of src/recovered/menu_menu_execute.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x8BCC: MenuExecute (400 bytes), the per-frame menu update; its 400-byte .text is exactly the retail allocation (last routine of the MENU code). */
#include "sf3/recovered.h"

/* MenuExecute (SF2 SYPHON.MAP order name): per-frame menu update - starts the menu (saving the sound settings) before the first update tick, allocates the menu once, runs the mode update callback and the cursor/fade/plasma/joystick work. Renamed labels: menuNextUpdate_8014F468->menuNextUpdate_8014F96C, MenuCallee_8014E684->iMenuStart, MenuCallee_8014E2D4->iMenuAllocate, menuEndTime_8014F46C->menuEndTime_8014F970, MenuCallee_8014EC28->iMenuGenericStart, menuWord_8014F478->menuWord_8014F97C, MenuCallee_8014D33C->iMenuMoveCursor, MenuCallee_8014D66C->iMenuJoystickHandle, menuTables_8014F484->menuTables_8014F988. */
/* iMenuGenericStart (MENU2 +0x82D8, 1108 bytes) is grouped with MenuExecute (+0x872C, 348 bytes): the 1,456-byte .text is exactly the retail allocation 0x82D8-0x8888. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0852C, SF2 637040a). Menu font at MenuGlobal+16000 (SF2 +13672). Name from the SF2 SYPHON.MAP (iMenuGenericStart, 1108 bytes). Renamed SF2-address labels: D_80142580->D_80146D58, D_8014AEEC->D_8014F470, D_8014B4D8->D_8014FA50, D_8014B578->D_8014FAF4, D_8014B580->D_8014FAFC, D_8014B5A8->D_8014FB24, D_8014B5C4->D_8014FB40, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iMenuGenericStart: MENU overlay mode text builder: clears the menu string-ticket pool, picks the current mode (or the mode mapped from the current item), runs its init hook when restarting, skips used font slots for mode 10, then for each entry from the start index builds one to three strings by entry type (plain, dashed, on/off or slider pairs via iCreateMultiString, fixed labels), adds them to the menu text window, records their tickets and advances the font cursor; it truncates the mode on a full window and finally runs the mode's done and enter hooks. */
void iMenuGenericStart(int32_t start);


// SYM menuTime_801223B8=0x801223B8
// SYM menuNextUpdate_8014F96C=0x8014F468
// SYM menuEndTime_8014F970=0x8014F46C
// SYM menuWord_8014F97C=0x8014F478
// SYM menuTables_8014F988=0x8014F484
// SYM menuFlag_801219AC=0x801219AC
// SYM menuBase_80117688=0x80117688
// SYM mCursorStep=0x8014F748
// SYM iMenuStart=0x8014E684
// SYM MenuCallee_80062D10=0x80062D10
// SYM iMenuAllocate=0x8014E2D4
// SYM iMenuGenericStart=0x8014EC28
// SYM iMenuMoveCursor=0x8014D33C
// SYM MenuCallee_800C54EC=0x800C54EC
// SYM iMenuJoystickHandle=0x8014D66C
// SYM MenuCallee_800AA6AC=0x800AA6AC
// SYM MenuCallee_8005DC60=0x8005DC60
typedef struct MenuSlotTable { uint8_t unknown0[24]; void (*update)(void); uint8_t unknown28[4]; } MenuSlotTable;
extern uint32_t menuTime_801223B8;
extern uint32_t menuNextUpdate_8014F96C;
extern uint32_t menuEndTime_8014F970;
extern int32_t menuWord_8014F97C;
extern MenuSlotTable menuTables_8014F988[];
extern int32_t menuFlag_801219AC;
extern SfAddress menuBase_80117688;
extern int32_t mCursorStep[2];
extern void iMenuStart(void);
extern void MenuCallee_80062D10(int32_t a, int32_t b);
extern void iMenuAllocate(void);
extern void iMenuGenericStart(int32_t a);
extern void iMenuMoveCursor(void);
extern void MenuCallee_800C54EC(uint8_t *fade);
extern void iMenuJoystickHandle(void);
extern void MenuCallee_800AA6AC(void);
extern void MenuCallee_8005DC60(void);

void MenuExecute(void)
{
    extern int32_t SysSoundGetMasterVolume(uint32_t index);
    extern int32_t SysSoundGetStereoFlag(void);
    extern int16_t D_8014F6CC, D_8014F6CE, palSavedVolume2, D_8014F6D0;
    uint8_t *fade;

    if (menuTime_801223B8 < menuNextUpdate_8014F96C) {
        iMenuStart();
        D_8014F6CC = SysSoundGetMasterVolume(0);
        D_8014F6CE = SysSoundGetMasterVolume(1);
        palSavedVolume2 = SysSoundGetMasterVolume(2);
        D_8014F6D0 = (uint8_t)SysSoundGetStereoFlag();
    }
    if (!menuFlag_801219AC) {
        MenuCallee_80062D10(0, 8);
        iMenuAllocate();
    }
    if (menuTime_801223B8 == menuEndTime_8014F970) {
        iMenuGenericStart(-1);
    } else if (menuEndTime_8014F970 < menuTime_801223B8) {
        if (menuTables_8014F988[menuWord_8014F97C].update)
            menuTables_8014F988[menuWord_8014F97C].update();
    }
    if (!(menuTime_801223B8 < menuNextUpdate_8014F96C)) {
        fade = (uint8_t *)(uintptr_t)(menuBase_80117688 + (0x1E6B0 + SF3_PAL_MENU_DELTA_B));
        if (mCursorStep[0] || mCursorStep[1])
            iMenuMoveCursor();
        MenuCallee_800C54EC(fade);
        if (*fade != 26)
            *fade = (*fade + 26) >> 1;
        iMenuJoystickHandle();
        MenuCallee_800AA6AC();
        MenuCallee_8005DC60();
    }
}

/* SF3 unit: menu_menu_function_05500 | iWeaponLoader */
#include "sf3/menu_peer_names.h"
/* PAL adaptation of src/recovered/menu_menu_function_05500.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x56CC: iMapLoadingDone. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round75.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede iMapLoadingDone (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05098, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift); 40 pictures (SF2 34), special id 0x20 (SF2 0x17), 3000-byte palette copy +0xC20 -> +0x3B00 (SF2 2500, +0xAF0 -> +0x3200). Name from the SF2 SYPHON.MAP (iWeaponLoader). Renamed SF2-address labels: D_8013E6AA->D_80142EAA, D_801424E8->D_80146D08, D_801424F4->D_80146D14, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F6C4. */
/* iWeaponLoader: Chained menu picture loader. For an index below 40 it uploads the picture already streamed into the work buffer (MenuGlobal_80117688+0x6C74) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 40 and above it copies the buffer into the palette area, runs MenuFunction_00F2C over the 40 entries and sets flag 0x40. */
void iWeaponLoader(uint32_t index)
{
    struct HogName { int32_t word[3]; };
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F6C4;
    extern uint16_t POSITION;
    extern uint16_t D_80142EAA;
    extern struct HogName D_80146D08;
    extern char D_80146D14[];
    extern int32_t iGetWeaponID(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void MenuFunction_00F2C(int32_t count, uint8_t *dst, uint8_t *src);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    uint8_t *base = MenuGlobal_80117688;
    uint8_t *buffer = base + (0x6c74 + SF3_PAL_MENU_DELTA_B);
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 40) {
        sprite = base + (0x1dccc + SF3_PAL_MENU_DELTA_B) + index * 44;
        first = iGetWeaponID(0);
        texture[0] = buffer;
        EGSTextureCreate(texture);
        EGSTextureCreateSprite(texture, sprite, POSITION + 0x27, D_80142EAA - 0x56, 0, 0);
        EGSTextureLoad(texture);
        *(int32_t *)(sprite + 0x24) = 3;
        DrawSync(0);
        if (MenuGlobal_8014F6C4 & 0x40)
            return;
        index++;
        do {
            id = iGetWeaponID(index);
            if (id != first) {
                if (id == 0x20)
                    *(struct HogName *)name = D_80146D08;
                else
                    MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)buffer, 0x17000, index, (SfAddress)iWeaponLoader);
            } else
                ok = StreamHogBlock(D_80146D14, (SfAddress)buffer, 0x17000, -1, (SfAddress)iWeaponLoader);
            if (!ok)
                return;
            index++;
        } while (id != first);
    } else {
        EGSMiscMemcpy(base + 0xc84, buffer, 3137);
        MenuFunction_00F2C(0x28, base + (0x3b00 + 0x28c), base + 0xc84);
        MenuGlobal_8014F6C4 |= 0x40;
    }
}

/* SF3 unit: menu_menu_map_section_0e38 | iDrawInstructions */
/* PAL adaptation of src/recovered/menu_menu_map_section_0e38.c. Address notes refer to the US source. */
#include "sf2/recovered.h"

void iDrawInstructions(int32_t first, int32_t second)
{
    typedef struct { int16_t x; int16_t y; int16_t w; int16_t h; } TextRect;
    extern int32_t TextAddString(int32_t window, char *text, int32_t x, int32_t font);
    extern void TextStringMakeNoise(int32_t string, int32_t on);
    extern void TextStringLength(int32_t string, int32_t on);
    extern TextRect *TextStringRect(int32_t string, int32_t which);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    extern int32_t MenuGlobal_80117688;
    extern char MenuInstructionFormat_80146C28[];
    extern int32_t mMenuWindowB8;
    extern int32_t MenuGlobal_8014FB60[];
    extern int32_t MenuGlobal_8014FB64;
    extern char *MenuInstructionText_80150058[];
    int32_t *shown = MenuGlobal_8014FB60;
    char buffer[40];
    char *text;
    int32_t font;
    int32_t string;
    TextRect *rect;

    if (*shown != first || MenuGlobal_8014FB64 != second) {
        *shown = first;
        MenuGlobal_8014FB64 = second;
        if (mMenuWindowB8 != -1) {
            register int32_t none __asm__("$3") = 10;
            if (first == none) {
                TextRemoveWindow(mMenuWindowB8);
            } else {
                TextRemoveWindowNow(mMenuWindowB8);
            }
        }
        if (first != 10) {
            text = MenuInstructionText_80150058[first];
            if (second != 10) {
                sprintf(buffer, MenuInstructionFormat_80146C28, text, MenuInstructionText_80150058[second]);
            } else {
                strcpy(buffer, text);
            }
            font = MenuGlobal_80117688 + (0x5820 + PAL_INSTRUCTION_SHIFT);
            TextSetWindowJustification(mMenuWindowB8, 0);
            TextSetWindowColor(mMenuWindowB8, 0x82, 0xA0, 0xC8);
            string = TextAddString(mMenuWindowB8, buffer, -1, font);
            TextStringMakeNoise(string, 1);
            TextStringLength(string, 1);
            if (first == 9) {
                TextMoveString(string, 0x60, 0x60);
            } else {
                rect = TextStringRect(string, 0);
                if (rect->h >= 13) {
                    TextMoveString(string, rect->x + rect->w / 2, rect->y - 8);
                }
            }
        }
    }
}

/* SF3 unit: menu_menu_open_slots_22a8 | MenuOpenSlots_22A8 */
#include "sf3/menu_names.h"
/* PAL adaptation of src/recovered/menu_menu_open_slots_22a8.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x22A8. */
#include "sf2/recovered.h"

extern uint8_t *menuState_80117688;
extern int32_t menuCurrent_8014F6C0;
extern void MenuNative_800A6998(void);
extern int32_t MenuCallee_2168(int32_t index);
extern void MenuCallee_178C(int32_t value, int32_t a, int32_t b, void (*callback)(void));
extern void MenuCallee_21C8(void);
extern uint8_t MenuCallee_204C(void);
extern void MenuCallee_0E9C(int32_t a, int32_t b);

void iExecuteWeapon(void)
{
    int32_t *slots = (int32_t *)(menuState_80117688 + (15104 + 0x28c));
    int32_t *slot = slots;
    int32_t i;
    for (i = 0; i < 40; i++, slot++) {
        if (*slot == 0) {
            MenuNative_800A6998();
        }
    }
    MenuCallee_178C(slots[MenuCallee_2168(menuCurrent_8014F6C0)], 1, 0, MenuCallee_21C8);
    if (MenuCallee_204C()) {
        MenuCallee_0E9C(3, 4);
    } else {
        MenuCallee_0E9C(4, 10);
    }
}

/* SF3 unit: menu_preinitialize_map | iPreinitializeMap */
/* PAL adaptation of src/recovered/menu_preinitialize_map.c. Address notes refer to the US source. */
/* PAL retail MENU +0x587C. */
#define MAP_TEXT_COUNT 6
#define MAP_STREAM_CAPACITY 0x17000
#include "menu_map_initializer.inc"

/* SF3 unit: menu_setup_sprite_pair | MenuSetupSpritePair */
/* PAL adaptation of src/recovered/menu_setup_sprite_pair.c. Address notes refer to the US source. */
/* SF3 retail MENU.OVL +0x5764. Recovered from the MENU2 counterpart.
 * MenuSetupSpritePair is a descriptive reconstruction name. */
#include <stdint.h>

typedef uint32_t SfAddress;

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
extern void EGSTextureCreate(int32_t *work, SfAddress base);
extern void EGSTextureCreateSprite(int32_t *work, MenuSprite44 *sprite, int32_t a, int32_t b, int32_t c, int32_t d);
extern void MenuCallee_800F4098(int32_t a);
extern void EGSTextureLoad(int32_t *work);
extern void MenuCallee_8014C01C(int32_t a);

void MenuSetupSpritePair(int32_t index)
{
    int32_t work[12];
    MenuSprite44 *sprite;
    SfAddress base = menuBase_80117688;

    work[0] = base + (27764 + SF3_PAL_MENU_DELTA_B);
    sprite = (MenuSprite44 *)((uint8_t *)(uintptr_t)base + (index * 88 + 0x1DC74 + SF3_PAL_MENU_DELTA_B));
    EGSTextureCreate(work, base);
    EGSTextureCreateSprite(work, sprite, 0, 8, 0, 0);
    sprite[0].mode = 6;
    sprite[1] = sprite[0];
    sprite[0].y = 256;
    sprite[1].z += 2;
    sprite[1].x += 256;
    sprite[1].y -= 256;
    MenuCallee_800F4098(0);
    EGSTextureLoad(work);
    MenuCallee_8014C01C(1);
}


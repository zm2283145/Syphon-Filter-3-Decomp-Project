/* SF3 retail BIN/MENU.OVL +0x712C..+0x829C: iMenuJoystickHandle (2,920 bytes), iMenuTextFinallyHere (396), MenuFunction_07E20 (948) and iMenuStart (200), linked as one 4,464-byte .text that is exactly the retail allocation. iMenuJoystickHandle is ported from the SF2 reconstruction (src/recovered/overlay_claude_co1.c, SF2 branch claude/sf2-match-ovl a9e5897, MIT); iMenuTextFinallyHere/MenuFunction_07E20 from SF2 src/recovered/overlay_menu_ovlb7.c and iMenuStart from SF2 src/recovered/overlay_menu_round118.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT). SF3 copies 776 words from interface offset 0x6C74, sets up 120 strings, places the font at 0x3BA0 and asks query text 76 (SF2: 700, 0x5F9C, 118, 0x3288 and 75). MenuFunction_07E20 is named by its MENU.OVL file offset; it allocates the menu work area, streams the menu HOG block with iMenuTextFinallyHere as the completion callback, and builds the text windows, frame lines and plasma. */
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
    extern int16_t D_8014F6CC, D_8014F6CE, D_8014F6D0;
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
    if (SysSoundGetMasterVolume(0) == 127 && SysSoundGetMasterVolume(1) < 2 && !(uint8_t)SysSoundGetStereoFlag()) {
        D_8014FBB0++;
        for (i = 0; i < 3; i++) {
            cheat = &D_8014FB44[i];
            if (mMenuMode == cheat->mode && mCurItem == cheat->item && buttons == cheat->buttons) {
                SysPlaySong(5, 1, 0, 0);
                gCheatInfo |= D_8014FB50[i];
                SysSoundSetStereoFlag(D_8014F6D0);
                SysSoundSetMasterVolume(0, D_8014F6CC);
                SysSoundSetMasterVolume(1, D_8014F6CE);
                iMenuStop();
                return;
            }
        }
        if (!(D_8014FBB0 & 0x1f))
            SysPlaySong(5, 0, 0, 0);
    }
}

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
    struct SF2Font16 *font = (struct SF2Font16 *)(base + 0x3ba0);
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + 0x6c74, 776);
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

typedef struct SfMenuIfaceView {
    uint8_t pad[0x21c];
    SfAddress menu;
} SfMenuIfaceView;

typedef struct SfMenuSpriteView {
    uint8_t pad[4];
    uint16_t h4;
} SfMenuSpriteView;

typedef struct SfMenuPlasma {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    int32_t speed;
} SfMenuPlasma;

void MenuFunction_07E20(void)
{
    extern uint8_t gInterface[];
    extern char *gLevelNames[];
    extern int16_t MenuShort_8012E2C4;
    extern uint8_t *MenuGlobal_80122720;
    extern int32_t mMenuWindowB0;
    extern int32_t mMainMenuWindow;
    extern int32_t mMenuWindowB8;
    extern int32_t mMenuWindowBC;
    extern char D_80146D7C[];
    extern char D_80146D8C[];
    extern uint8_t D_80146988[];
    extern uint8_t D_80146978[];
    extern uint8_t *EGSDisplayPacketAreaMalloc(uint32_t size);
    extern void TextActivateAllWindows(int32_t on);
    extern void StoreImage(void *rect, void *data);
    extern void PlasmaInitPalette(int32_t count, void *keys);
    extern void PlasmaInit(SfMenuPlasma *plasma, int32_t width, int32_t height, int32_t type);
    extern void MenuPlasmaCallee_800C5168(SfMenuPlasma *plasma, uint8_t *sprite,
                                          int32_t a, int32_t b);
    char name[32];
    uint8_t *base;
    uint8_t *lines;
    SfMenuPlasma *plasma;
    uint8_t *sprite;
    uint32_t header;
    uint32_t row;
    int32_t i;
    int32_t top;
    int32_t bottom;
    uint32_t xy0;
    uint32_t xy1;

    base = EGSDisplayPacketAreaMalloc(0x1eebc);
    ((SfMenuIfaceView *)gInterface)->menu = (SfAddress)base;
    sprintf(name, D_80146D7C, gLevelNames[MenuShort_8012E2C4]);
    header = LevelGetMenuHogHeader();
    *(uint32_t *)(base + 0x6c70) = header;
    OpenHogForStreaming(name, (SfHogSectorHeaderView *)header);
    StreamHogBlock(D_80146D8C, (SfAddress)(base + 0x6c74), 0x17000, -1,
                   (SfAddress)iMenuTextFinallyHere);
    *(int32_t *)(base + 0x1e28c) = 0;
    TextSpriteInitialize(base + 0x3ba0, 46);
    TextSpriteInitialize(base + 0x3e80, 410);
    TextSpriteInitialize(base + 0x5820, 25);
    TextActivateAllWindows(0);
    mMenuWindowB0 = TextAddWindow(-140, -91, 165, 168);
    mMainMenuWindow = TextAddWindow(65, 12, 90, 100);
    mMenuWindowBC = TextAddWindow(44, -80, 109, 70);
    mMenuWindowB8 = TextAddWindow(-140, 80, 165, 10);
    TextSetWindowColor(mMenuWindowB0, 110, 130, 200);
    TextSetWindowColor(mMenuWindowBC, 110, 130, 200);
    TextSetWindowColor(mMainMenuWindow, 110, 130, 200);
    TextSetWindowJustification(mMainMenuWindow, 0);
    TextSetWindowMini(mMenuWindowBC, 1);
    TextSetWindowJustification(mMenuWindowB8, 0);
    lines = base + 0x69d0;
    for (row = 0, top = 10, bottom = 21; row < 6; top += 16, row++, bottom += 16) {
        for (i = 0; i < 4; i++) {
            xy0 = ((i & 2) ? 155 : 65) | (((i & 2) ? bottom : top) << 16);
            xy1 = ((i & 1) ? 155 : 65) | ((!(i & 1) ? bottom : top) << 16);
            EGSDisplayBuildLineF(lines + (i + row * 4) * 24, 0x00c8826e, xy0, xy1);
        }
    }
    DrawSync(0);
    StoreImage(D_80146988, base + 0x1e2b0);
    plasma = (SfMenuPlasma *)(base + 0x1e6b0);
    PlasmaInitPalette(4, D_80146978);
    PlasmaInit(plasma, 16, 64, 26);
    plasma->b4 = 8;
    plasma->b6 = 4;
    plasma->b5 = 32;
    plasma->b7 = 32;
    plasma->mode |= 2;
    plasma->speed = 4075;
    sprite = base + 0x6c10;
    MenuPlasmaCallee_800C5168(plasma, sprite, 1, 1);
    *(uint32_t *)(sprite + 12) = 0x2c604040;
    sprite[15] |= 2;
    ((SfMenuSpriteView *)sprite)->h4 = 2;
    *(uint16_t *)(sprite + 6) = 1;
    EGSDisplayAddPoly(MenuGlobal_80122720, sprite);
}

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

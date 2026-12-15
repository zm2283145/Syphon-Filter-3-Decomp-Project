/* SF3 unit: menu_menu_resume_audio_0478 | MenuResumeAudio_0478 */
/* SF3 retail BIN/MENU.OVL +0x478. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void MenuCallee_8008FFC4(int32_t value);
extern void MenuCallee_8008FCD8(int32_t a, int32_t b);
extern uint8_t MenuCallee_80090028(void);
extern void MenuNative_800907A4(void);

void MenuResumeAudio_0478(void)
{
    MenuCallee_8008FFC4(1);
    MenuCallee_8008FCD8(1, 27);
    if (MenuCallee_80090028()) {
        MenuNative_800907A4();
    }
}

/* SF3 unit: menu_i_get_shown_objectives | iGetShownObjectives */
/* SF3 retail BIN/MENU.OVL +0x4C0. Counterpart name from the SF2 SYPHON.MAP:
 * iGetShownObjectives (40 bytes) follows iMenuVolumeMusicStop (72 bytes) there,
 * the same pair as SF3 MENU +0x478 / +0x4C0. Returns the objective bits that are
 * shown but neither completed nor failed. Word names are authored guesses shared
 * with the MAIN objective script sources. */
#include "sf2/recovered.h"

typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t shown_10;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;

uint32_t iGetShownObjectives(void)
{
    uint32_t shown;

    shown = gObjectives->shown_10;
    shown &= ~(gObjectives->completed_04 | gObjectives->failed_08);
    return shown;
}

/* SF3 unit: menu_menu_world_to_map_054c | MenuWorldToMap_054C */
/* SF3 retail BIN/MENU.OVL +0x54C. Name is a guess: packs a world position into map
 * coordinates. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_054C(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[0] / 37 - 24;
    b = position[2] / -37 - 104;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

/* SF3 unit: menu_menu_map_section_05b0 | MenuMapSection_05B0 */
/* SF3 retail BIN/MENU.OVL +0x5B0. Name is a guess: map-section test on the player's
 * position (returns 1, 2 or 3). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_05B0(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -1439) {
        if ((int32_t)position.word[0] < -1300 || (int32_t)position.word[1] < -2300) {
            return 1;
        }
        return 2;
    }
    return 3;
}

/* SF3 unit: menu_menu_map_section_0754 | MenuMapSection_0754 */
/* SF3 retail BIN/MENU.OVL +0x754. Name is a guess: map-section test on the player's position words 0/1. */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_0754(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[0] > 6000 && (int32_t)position.word[1] < 1600) {
        return 2;
    }
    return 1;
}


/* SF3 unit: menu_menu_map_section_y_0824 | MenuMapSectionY_0824 */
/* SF3 retail BIN/MENU.OVL +0x824. Name is a guess: map-section test on the player's
 * position word 1 (returns 2 below -3100, else 1). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSectionY_0824(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -3100) {
        return 2;
    }
    return 1;
}

/* SF3 unit: menu_menu_world_to_map_087c | MenuWorldToMap_087C */
/* SF3 retail BIN/MENU.OVL +0x87C. Name is a guess: packs a world position into map
 * coordinates. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_087C(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[2] / 54 - 51;
    b = position[0] / 56 + 21;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

/* SF3 unit: menu_menu_map_section_08e0 | MenuMapSection_08E0 */
/* SF3 retail BIN/MENU.OVL +0x8E0. Name is a guess: map-floor test on the player's position word 1. */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_08E0(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -150) {
        return 1;
    }
    if ((int32_t)position.word[1] < 530) {
        return 2;
    }
    if ((int32_t)position.word[1] < 1100) {
        return 3;
    }
    return 4;
}

/* SF3 unit: menu_menu_world_to_map_0a74 | MenuWorldToMap_0A74 */
/* SF3 retail BIN/MENU.OVL +0xA74. Name is a guess: packs a world X/Z position into map
 * coordinates (x / -88 - 38 low half, z / 98 - 84 high half). */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0A74(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[0] / -88 - 38;
    b = position[2] / 98 - 84;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

/* SF3 unit: menu_menu_world_to_map_0ad4 | MenuWorldToMap_0AD4 */
/* SF3 retail BIN/MENU.OVL +0xAD4. Name is a guess: packs a world position into map
 * coordinates. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0AD4(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    a = position[2] / 94 - 163;
    b = position[0] / 94 - 4;
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

/* SF3 unit: menu_menu_world_to_map_0b38 | MenuWorldToMap_0B38 */
/* SF3 retail BIN/MENU.OVL +0xB38. Name is a guess: packs a world X/Z position into map
 * coordinates using one of two scales split at Z = -5000. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0B38(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    if (position[2] > -5000) {
        a = position[2] / 31 - 69;
        b = position[0] / 35 - 5;
    } else {
        a = position[2] / 64 + 328;
        b = position[0] / 68 - 2;
    }
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

/* SF3 unit: menu_menu_map_section_z_0bec | MenuMapSectionZ_0BEC */
/* SF3 retail BIN/MENU.OVL +0xBEC. Name is a guess: map-section test on the player's
 * position word 2 (returns 1 at or below -5000, else 2). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSectionZ_0BEC(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[2] > -5000) {
        return 2;
    }
    return 1;
}


/* SF3 unit: menu_menu_map_section_0d08 | MenuMapSection_0D08 */
/* SF3 retail BIN/MENU.OVL +0xD08. Name is a guess: map-section test on the player's position words 1/0. */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_0D08(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -300 && (int32_t)position.word[0] > -1000) {
        return 2;
    }
    return 1;
}


/* SF3 unit: menu_menu_world_to_map_0d74 | MenuWorldToMap_0D74 */
/* SF3 retail BIN/MENU.OVL +0xD74. Name is a guess: packs a world position into map
 * coordinates with two scales split at Y = -400. */
#include "sf2/recovered.h"

int32_t MenuWorldToMap_0D74(int32_t *position, uint32_t *out)
{
    int32_t a;
    int32_t b;
    if (position[1] > -400) {
        a = position[0] / 42 - 70;
        b = position[2] / -42 + 23;
    } else {
        a = position[0] / 59 - 177;
        b = position[2] / -58 + 38;
    }
    *out = (a & 0xFFFF) | (b << 16);
    return 1;
}

/* SF3 unit: menu_menu_map_section_0e38 | MenuMapSection_0E38 iDrawInstructions */
/* SF3 retail BIN/MENU.OVL +0xE38. Name is a guess: map-section test (3 below Y -400,
 * otherwise the section from MENU+0x4E8). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;
extern int32_t MenuMapSection_04E8(void);

int32_t MenuMapSection_0E38(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -400) {
        return 3;
    }
    return MenuMapSection_04E8();
}

/* iDrawInstructions: SF3 retail BIN/MENU.OVL +0xE9C (444 bytes), grouped in this source with
 * MenuMapSection_0E38 so the emitted .text (100 + 444 = 544 bytes) is exactly the retail
 * allocation 0xE38-0x1058. Name from the SF2 SYPHON.MAP order (iLabs1WhichMap, iDrawInstructions,
 * iSetTargetRect; SF2 callers pass (first, second) with 10 meaning none); the existing MENU sources
 * already link it as iDrawInstructions at 0x801477EC. Own reconstruction (no SF2 source exists).
 * Shows the instruction line text[first] (or "text[first] / text[second]" through the format at
 * 0x80146C28) in window 0x8014F6B8 unless it is already showing; 10 removes it.
 * The constant 10 in the window-removal test takes $v1 in retail; the local register hint
 * (`register ... __asm__("$3")`) reproduces that allocation and emits no extra code. */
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
            font = MenuGlobal_80117688 + 0x5820;
            TextSetWindowJustification(mMenuWindowB8, 0);
            TextSetWindowColor(mMenuWindowB8, 0x82, 0xA0, 0xC8);
            string = TextAddString(mMenuWindowB8, buffer, -1, font);
            TextStringMakeNoise(string, 1);
            TextStringLength(string, 1);
            if (first == 9) {
                TextMoveString(string, 0x60, 0x58);
            } else {
                rect = TextStringRect(string, 0);
                if (rect->h >= 13) {
                    TextMoveString(string, rect->x + rect->w / 2, rect->y - 8);
                }
            }
        }
    }
}
/* SF3 unit: menu_i_set_target_rect | iSetTargetRect */
/* SF3 retail BIN/MENU.OVL +0x1058. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb4.c (MIT). */
#include "sf2/recovered.h"

void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h)
{
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    int32_t dx, dy, dw, dh;
    *(int32_t *)&mSelectionRect.target[0] = ((x << 6) & 0xffff) | (y << 22);
    *(int32_t *)&mSelectionRect.target[2] = ((w << 6) & 0xffff) | (h << 22);
    dx = mSelectionRect.target[0] - mSelectionRect.current[0];
    dy = mSelectionRect.target[1] - mSelectionRect.current[1];
    dw = mSelectionRect.target[2] - mSelectionRect.current[2];
    dh = mSelectionRect.target[3] - mSelectionRect.current[3];
    mSelectionRect.step[0] = dx / 4;
    mSelectionRect.step[1] = dy / 4;
    mSelectionRect.step[2] = dw / 4;
    mSelectionRect.step[3] = dh / 4;
}

/* SF3 unit: menu_i_menu_set_menu | iMenuSetMenu */
/* iMenuSetMenu: ported from SF2 src/recovered/overlay_sweep_round10.c (SF2 MENU 0x801430DC, 744 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 MENU +0x11E8 twin; SF3 selects interface mode 8 (SF2 7) and
 * writes the menu fade byte at +0x1E6B0 (SF2 +0x1D958). */
#include "sf2/recovered.h"

/* iMenuSetMenu: Switches the active menu: calls the leave and enter hooks, rebuilds the menu text window and strings, and updates the interface mode and menu music. */
void iMenuSetMenu(int32_t mode) {
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014AEDC;
    extern uint8_t mPrevMenuDepth;
    extern int32_t MenuGlobal_8014B1B4[];
    extern int32_t mCurItem;
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern uint8_t D_8014AEEC[];
    extern struct SF2MenuStack2 { uint8_t item; uint8_t mode; } D_8014B388[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern char D_801423FC[];
    int32_t old = mMenuMode;
    struct SF2MenuMode32 *cur = &mMenuModes[old];
    struct SF2MenuMode32 *dst = &mMenuModes[mode];

    InterfaceSetMode(0, 8);
    MenuGlobal_80114920[0x1E6B0] = 0x96;
    if (cur->leave != 0 && (mode != 0 || old != D_8014AEEC[D_8014B388[mPrevMenuDepth].mode]))
        cur->leave(mode);
    if (old == 0) {
        uint8_t next = D_8014AEEC[mCurItem];
        if (mMenuModes[next].leave != 0 && mode != next)
            mMenuModes[next].leave(mode);
    } else if (MenuGlobal_8014B1B4[0] != -1 && old != 5 && mode != 5) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014B1B4[0], D_801423FC));
        MenuGlobal_8014B1B4[0] = -1;
    }
    if (mode == 0 && old == D_8014AEEC[D_8014B388[mPrevMenuDepth].mode]) {
        if (cur->enter != 0)
            cur->enter(0x7F);
        mMenuMode = 0;
    } else if (old == 0 && mode == D_8014AEEC[mCurItem]) {
        mCurItem = 0;
        mMenuMode = mode;
        if (dst->enter != 0)
            dst->enter(0);
    } else {
        TextRemoveWindow(MenuGlobal_8014AC30);
        TextRemoveWindow(MenuGlobal_8014AC3C);
        mCurItem = 0;
        mMenuMode = mode;
        mMenuChangeTime = gSystemTick[0] + 10;
    }
    TextSetWindowColor(MenuGlobal_8014AC30, 0x6E, 0x82, 0xC8);
    if (mode == 5 && MenuGlobal_8014AEDC != 1)
        TextSetWindowJustification(MenuGlobal_8014AC30, 0);
    else
        TextSetWindowJustification(MenuGlobal_8014AC30, -1);
    SysPlaySong(5, 1, 0, 0);
}

/* SF3 unit: menu_i_menu_push_menu | iMenuPushMenu */
/* SF3 retail BIN/MENU.OVL +0x14D0. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb4.c (MIT). */
#include "sf2/recovered.h"

void iMenuPushMenu(int32_t mode)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern void iMenuSetMenu(int32_t mode);
    int32_t i;
    while (mPrevMenuDepth >= 10) {
        for (i = 0; i < 10; i++) {
            mPrevMenuModes[i].mode = mPrevMenuModes[i + 1].mode;
            mPrevMenuModes[i].item = mPrevMenuModes[i + 1].item;
        }
        mPrevMenuDepth--;
    }
    mPrevMenuModes[mPrevMenuDepth].mode = mMenuMode;
    mPrevMenuModes[mPrevMenuDepth].item = mCurItem;
    mPrevMenuDepth++;
    iMenuSetMenu(mode);
}

/* SF3 unit: menu_i_menu_pop_menu | iMenuPopMenu */
/* SF3 retail BIN/MENU.OVL +0x15D4. Counterpart name from the SF2 SYPHON.MAP
 * (iMenuPopMenu follows iMenuPushMenu there with the same 160-byte extent).
 * Inverse of iMenuPushMenu: pops the saved mode/item pair. */
#include "sf2/recovered.h"

void iMenuPopMenu(void)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[20];
        void (*select)(int32_t item);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void MenuResumeAudio_0478(void);
    extern void iMenuSetMenu(int32_t mode);
    MenuResumeAudio_0478();
    if (mPrevMenuDepth != 0) {
        mPrevMenuDepth--;
        iMenuSetMenu(mPrevMenuModes[mPrevMenuDepth].mode);
        mCurItem = mPrevMenuModes[mPrevMenuDepth].item;
        if (mMenuMode == 0) {
            mMenuModes[0].select(mCurItem);
        }
    }
}

/* SF3 unit: menu_menu_set_paused_1674 | MenuSetPaused_1674 */
/* SF3 retail BIN/MENU.OVL +0x1674. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t menuPending_80122374;
extern uint16_t menuFlags_80123666;
extern void MenuNative_8002C888(int32_t value);
extern void MenuCallee_829C(void);
extern void MenuNative_800907A4(void);
extern void MenuNative_80062D10(int32_t a, int32_t b);

void MenuSetPaused_1674(int32_t paused)
{
    if (paused) {
        MenuNative_8002C888(5);
        MenuCallee_829C();
        MenuNative_800907A4();
        MenuNative_80062D10(0, 0);
        menuFlags_80123666 &= 0xFFFE;
    } else if (menuPending_80122374) {
        MenuCallee_829C();
    }
}

/* SF3 unit: menu_peer_1494 | MenuFunction_01494 */
#include "sf3/recovered.h"

extern void MenuCallee_8014EBEC(void);
extern void MenuCallee_800907A4(void);
extern void MenuCallee_80062D10(uint32_t a, uint32_t b);
extern void MenuCallee_8002E3B8(void);

void MenuFunction_01494(int32_t enabled)
{
    if (enabled) {
        MenuCallee_8014EBEC();
        MenuCallee_800907A4();
        MenuCallee_80062D10(0, 0);
        MenuCallee_8002E3B8();
    }
}

/* SF3 unit: menu_i_menu_query_direct | iMenuQueryDirect */
/* SF3 retail BIN/MENU.OVL +0x178C: iMenuQueryDirect. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuQueryDirect, SF2 637040a).  Renamed SF2-address labels: D_8014AEC0->D_8014F948, D_8014AED0->D_8014F958, D_8014AED4->D_8014F95C, D_8014AF9C->D_8014FA24, MenuGlobal_8014AEDC->MenuGlobal_8014F964, MenuGlobal_8014AEE0->MenuGlobal_8014F968. */
/* iMenuQueryDirect: Opens a menu query: records the query type, switches to (or pushes) menu mode 5, stores the callback, query text and initial item, then by type draws the instruction line and sets the query answer state. */
void iMenuQueryDirect(int32_t text, int32_t type, int32_t item, void (*callback)(void))
{
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern int32_t MenuGlobal_8014F964;
    extern void (*MenuGlobal_8014F968)(void);
    extern int32_t D_8014F948;
    extern int32_t D_8014F958;
    extern int32_t D_8014F95C;
    extern int32_t D_8014FA24;
    extern void iMenuSetMenu(int32_t mode);
    extern void iMenuPushMenu(int32_t mode);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t *state = &D_8014FA24;
    MenuGlobal_8014F964 = type;
    if (mMenuMode == 5)
        iMenuSetMenu(5);
    else
        iMenuPushMenu(5);
    MenuGlobal_8014F968 = callback;
    D_8014F948 = text;
    mCurItem = item;
    switch ((uint32_t)type) {
    case 0:
        iDrawInstructions(8, 10);
    case 1:
        *state = 1;
        D_8014F958 = 0;
        D_8014F95C = 0;
        break;
    case 2:
        iDrawInstructions(0, 4);
        *state = 2;
        D_8014F958 = 2;
        D_8014F95C = 0;
        break;
    }
}

/* SF3 unit: menu_i_menu_set_on_off_item | iMenuSetOnOffItem */
/* SF3 retail BIN/MENU.OVL +0x18C0. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected)
{
    struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } *entry = item;
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    if (selected) {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 140, 240, 140);
            iSetStandardTargetRect(TextStringRect(entry->strings[2], 0));
        } else {
            TextSetStringIntensity(entry->strings[1], 240, 140, 140);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
            iSetStandardTargetRect(TextStringRect(entry->strings[1], 0));
        }
    } else {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 100, 60, 60);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
        } else {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 60, 100, 60);
        }
    }
}

/* SF3 unit: menu_function_019ec | MenuFunction_019EC */
#include <stdint.h>

/* SF3 retail BIN/MENU.OVL +0x19EC (416 bytes): MenuFunction_019EC. Placeholder offset name. Builds a menu slider
 * box: two flat lines for the bar and two flat quads for the knob, added to the text camera. SF1 counterpart:
 * MenuBuildSliderBox. */
void MenuFunction_019EC(void *object, int32_t y, int32_t width, int32_t value)
{
    struct SfMenuLine { uint32_t tag; int16_t z; uint8_t pad06[9]; uint8_t code; uint8_t pad10[8]; };
    struct SfMenuQuad { uint32_t tag; int16_t z; uint8_t pad06[9]; uint8_t code; uint8_t pad10[16]; };
    struct SfMenuBox { struct SfMenuLine lines[2]; struct SfMenuQuad quads[2]; };
    extern void *gTextCamera;
    extern void EGSDisplayBuildLineF(void *line, uint32_t rgb, int32_t xy0, int32_t xy1);
    extern void EGSDisplayAddPoly(void *display, void *poly);
    extern void EGSDisplayBuildPoly4F(void *quad, uint32_t rgb, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InterfacePlaceQuad(void *quad, void *display, int32_t pos, int32_t w, int32_t h);
    struct SfMenuBox *box = object;
    struct SfMenuQuad *quad = box->quads;
    struct SfMenuLine *line = box->lines;
    void *display = gTextCamera;
    int32_t i = 0;
    int32_t top = y << 16;
    int32_t half = width;
    int32_t xy0;
    int32_t x1;
    int32_t left;
    int32_t bottom;
    int32_t right;

    half /= 2;
    left = (-half - 0x39) & 0xFFFF;
    for (; i < 2; i++, line++) {
        xy0 = ((half - 0x39) & 0xFFFF) | top;
        if (i == 0)
            xy0 = left | top;
        x1 = value - half - 0x39;
        EGSDisplayBuildLineF(line, 0xC8826E, xy0, (x1 & 0xFFFF) | top);
        line->code |= 2;
        line->z = 2;
        EGSDisplayAddPoly(display, line);
    }
    for (i = 0; i < 2; i++, quad++) {
        right = x1 & 0xFFFF;
        bottom = y << 16;
        EGSDisplayBuildPoly4F(quad, 0xC8826E, 0, 0, 0, 0);
        quad->z = i;
        quad->code |= 2;
        EGSDisplayAddPoly(display, quad);
        InterfacePlaceQuad(quad, gTextCamera, right | bottom, i * 2 + 3, i + 1);
    }
}

/* SF3 unit: menu_i_execute_main | iExecuteMain */
/* SF3 retail BIN/MENU.OVL +0x1D44: iExecuteMain. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iExecuteMain, SF2 637040a). Its 7-entry jump table is checked at its retail .rdata address 0x80146C38. Renamed SF2-address labels: D_8014AE04->D_8014F88C, D_8014AEEC->D_8014F974, D_8014B624->D_801500B0. */
/* iExecuteMain: MENU main-menu select handler: switches on the current item; pushes menu 7 when D_8014F88C points at D_801500B0, pushes the item's mapped menu when weapons are available (item 1) or more than one briefing exists (item 4) or unconditionally (item 5), and otherwise plays the refusal sound. */
void iExecuteMain(void)
{
    extern int32_t mCurItem;
    extern uint8_t D_8014F974[];
    extern int32_t *D_8014F88C;
    extern int32_t D_801500B0[];
    extern uint8_t *gPlayerInfo;
    extern int32_t *gBriefings;
    extern void iMenuPushMenu(int32_t mode);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    switch (mCurItem) {
    case 0:
        if (D_8014F88C == D_801500B0) {
            iMenuPushMenu(7);
            break;
        }
        goto fail;
    case 1:
        if ((int32_t)WeaponNumAvailable(gPlayerInfo) <= 0)
            goto fail;
        goto push;
    case 4:
        if (gBriefings[3] < 2)
            goto fail;
    case 5:
    push:
        iMenuPushMenu(D_8014F974[mCurItem]);
        break;
    case 2:
    case 3:
    fail:
        SysPlaySong(5, 0, 0, 0);
        break;
    case 6:
        break;
    }
}

/* SF3 unit: menu_function_01e90 | MenuFunction_01E90 */
/* SF3 retail BIN/MENU.OVL +0x1E90. Recovered from an m2c draft (bulk sweep near-miss refinement); the name is a
 * placeholder. Dispatches the current menu option: option 1 pushes menu 2 (or, with the 0x80122388 byte set, runs
 * the 0x77 callee) and option 2 runs the zero-argument callee at +0x1E50 (or the same 0x77 callee). The empty case 0
 * reproduces the retail switch decision tree. */
#include "sf2/recovered.h"

extern int32_t MenuOptionFromIndex_3858(int32_t index);
extern void iMenuPushMenu(int32_t menu);
extern void MenuCallee_1890(int32_t id, int32_t a, int32_t b, int32_t c);
extern void MenuCallee_1E50(void);
extern uint8_t title2Byte_80122388;
extern int32_t MenuGlobal_8014F6C0;
extern int32_t MenuGlobal_8014F9C4;

void MenuFunction_01E90(void)
{
    switch (MenuOptionFromIndex_3858(MenuGlobal_8014F6C0)) {
    case 0:
        break;
    case 1:
        if (title2Byte_80122388 == 0) {
            MenuGlobal_8014F9C4 = 0x13;
            iMenuPushMenu(2);
        } else {
            MenuCallee_1890(0x77, 0, 0, 0);
        }
        break;
    case 2:
        if (title2Byte_80122388 == 0) {
            MenuCallee_1E50();
        } else {
            MenuCallee_1890(0x77, 0, 0, 0);
        }
        break;
    }
}

/* SF3 unit: menu_i_weapon_change_allowed | iExecuteOption iWeaponChangeAllowed */
/* SF3 retail BIN/MENU.OVL +0x204C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb6.c (MIT). */
#include "sf2/recovered.h"

/* iExecuteOption (MENU +0x1F78, 212 bytes) is grouped with iWeaponChangeAllowed (+0x204C, 284 bytes): the 496-byte .text is exactly the retail allocation 0x1F78-0x2168. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iExecuteOption, SF2 637040a). SF3 query texts 0x4D/0x4E/0x4B (SF2 0x4C/0x4D/0x4A); the case 8 block (menu 4) precedes the case 9 block (menu 1) as in the retail jump table. Renamed SF2-address labels: D_8014AF3C->D_8014F9C4. */
/* iExecuteOption: MENU options select handler: switches on the current item; items 0, 1 and 3 open confirmation queries 0x4C, 0x4D and 0x4A with their MENU callbacks, item 2 records the highest saved level plus one and pushes menu 2, and items 9 and 8 push menus 1 and 4. */
void iExecuteOption(void)
{
    extern int32_t mCurItem;
    extern int32_t D_8014F9C4;
    extern void MenuFunction_01418(void);
    extern void MenuFunction_01494(void);
    extern void MenuFunction_014D4(void);
    extern void MenuFunction_01634(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern int32_t SaveGetHighestLevel(void);
    extern void iMenuPushMenu(int32_t mode);
    switch (mCurItem) {
    case 0:
        MenuFunction_01634(0x4d, 2, 0, MenuFunction_014D4);
        break;
    case 1:
        MenuFunction_01634(0x4e, 2, 0, MenuFunction_01494);
        break;
    case 3:
        MenuFunction_01634(0x4b, 2, 0, MenuFunction_01418);
        break;
    case 2:
        D_8014F9C4 = SaveGetHighestLevel() + 1;
        iMenuPushMenu(2);
        break;
    case 8:
        iMenuPushMenu(4);
        break;
    case 9:
        iMenuPushMenu(1);
        break;
    }
}

uint8_t iWeaponChangeAllowed(void)
{
    extern SfAddress gPlayerInfo;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    uint32_t *cas = (uint32_t *)((SfAddress *)gPlayerInfo)[4];
    uint8_t mode = ((uint8_t *)cas)[12];
    if ((mode == 1 || mode == 2) && mode != 8
        && !testBit(cas, 12)
        && !testBit(cas, 13)
        && !testBit(cas, 11)
        && !(cas[2] & 0x80))
        return 1;
    return 0;
}

/* SF3 unit: menu_menu_apply_selection_21c8 | MenuApplySelection_21C8 */
/* SF3 retail BIN/MENU.OVL +0x21C8. Name is a guess (callback passed by MENU+0x22A8). */
#include "sf2/recovered.h"

extern uint8_t menuSelection_8014F980;
extern uint8_t menuLevelTable_8014FE08[];
extern uint8_t *menuPlayerActor_8012D79C;
extern uint8_t *menuState_80117688;
extern int32_t menuPool_80122720;
extern uint8_t MenuCallee_204C(void);
extern void MenuNative_80012918(int32_t pool, uint8_t *entry);
extern void MenuCallee_829C(void);
extern int32_t MenuCallee_2168(int32_t index);
extern void MenuNative_8006606C(uint8_t *actor, int32_t value, int32_t mode);
extern void MenuCallee_1890(int32_t message, int32_t a, int32_t b, int32_t c);

void MenuApplySelection_21C8(void)
{
    int32_t selection = menuLevelTable_8014FE08[menuSelection_8014F980 * 2 + 1];
    uint8_t *actor = menuPlayerActor_8012D79C;
    if (MenuCallee_204C()) {
        uint8_t *entry = menuState_80117688 + (selection * 44 + 0x1DCCC);
        if (*(int32_t *)(entry + 40)) {
            MenuNative_80012918(menuPool_80122720, entry);
        }
        MenuCallee_829C();
        MenuNative_8006606C(actor, MenuCallee_2168(selection), 0);
    } else {
        MenuCallee_1890(72, 0, 0, 0);
    }
}

/* SF3 unit: menu_menu_open_slots_22a8 | MenuOpenSlots_22A8 */
/* SF3 retail BIN/MENU.OVL +0x22A8. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *menuState_80117688;
extern int32_t menuCurrent_8014F6C0;
extern void MenuNative_800A6998(void);
extern int32_t MenuCallee_2168(int32_t index);
extern void MenuCallee_178C(int32_t value, int32_t a, int32_t b, void (*callback)(void));
extern void MenuCallee_21C8(void);
extern uint8_t MenuCallee_204C(void);
extern void MenuCallee_0E9C(int32_t a, int32_t b);

void MenuOpenSlots_22A8(void)
{
    int32_t *slots = (int32_t *)(menuState_80117688 + 15104);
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

/* SF3 unit: menu_function_02438 | iChangeGeneric iHandleOffScreen */
/* SF3 MENU +0x2438: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_02214) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014AF00->D_8014F988, MenuGlobal_8014AC30->MenuGlobal_8014F6B0, MenuGlobal_8014AC3C->MenuGlobal_8014F6BC, func_8014A67C->func_8014F0C8. */
#include "sf2/recovered.h"

/* iHandleOffScreen: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void iHandleOffScreen(int32_t n)
{
    struct MenuItem { int32_t a; int32_t b; int32_t *c; };
    struct MenuMode { struct MenuItem *items; int32_t pad[7]; };
    extern int32_t mMenuMode;
    extern struct MenuMode D_8014F988[];
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t MenuGlobal_8014F6BC;
    extern void func_8014F0C8(int32_t);
    struct MenuItem *items = D_8014F988[mMenuMode].items;
    int32_t cnt;
    int32_t i;

    for (i = n; i >= 0; i--)
        if (*items[i].c != -1)
            break;
    cnt = i + 1;
    for (; i >= 0; i--)
        *items[i].c = -1;
    TextRemoveWindowNow(MenuGlobal_8014F6B0);
    TextRemoveWindowNow(MenuGlobal_8014F6BC);
    func_8014F0C8(cnt);
}

/* iChangeGeneric: SF3 retail BIN/MENU.OVL +0x2504 (436 bytes). Name from the SF2 SYPHON.MAP order
 * (iExecuteCentering, iHandleOffScreen, iChangeGeneric, iChangeMain): the SF2 MAP gives
 * iHandleOffScreen 204 and iChangeGeneric 436 bytes, the same extents as iHandleOffScreen (+0x2438) and this
 * routine. Own reconstruction of the re-split tail of the old merged range; grouped in this source
 * so the emitted .text (204 + 436 = 640 bytes) is exactly the retail allocation.
 * Generic menu item change: dims the current item, wraps the new index, plays the move sound and
 * highlights the new item (or hands an off-screen item to iHandleOffScreen (+0x2438)). */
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
    extern void iHandleOffScreen(int32_t item);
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
            iHandleOffScreen(item);
        }
    }
}

/* SF3 unit: menu_i_change_main | iChangeMain */
/* SF3 retail BIN/MENU.OVL +0x26B8: iChangeMain (684 bytes). Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (iChangeMain, SF2 branch claude/sf2-match-ovl 87b658e). Main-menu polygons at MenuGlobal+0x69D0 (SF2 +0x5CF8). Renamed labels: D_8014AEEC->D_8014F974, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC30->MenuGlobal_8014F6B0, MenuGlobal_8014AC3C->MenuGlobal_8014F6BC. */
/* iChangeMain: Main menu item change: wraps the requested item (0..5), shows the instruction line for it (short help for the map, briefing and items that are unavailable: no second briefing page or no weapons), calls the previous item's link leave callback, un-highlights the old entry and its four polygons, switches mCurItem, drops the item windows, then highlights the new entry and its polygons and moves the target rectangle. */
void iChangeMain(int32_t item)
{
    struct MenuItem { int32_t unk0; int32_t unk4; int32_t *text; };
    struct MenuMode { int32_t unk0; int32_t unk4; void (*select)(void); int32_t unkC; int32_t unk10; void (*leave)(int32_t mode); void (*change)(int32_t item); int32_t unk1C; };
    struct Poly { int32_t unk0; int32_t unk4; int32_t unk8; uint32_t rgbc; int32_t unk10; int32_t unk14; };
    extern int32_t mCurItem;
    extern uint8_t D_8014F974[];
    extern struct MenuMode mMenuModes[];
    extern struct MenuItem mMainMenuEntries[];
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t MenuGlobal_8014F6BC;
    extern uint32_t mMenuChangeTime;
    extern uint8_t *gBriefings;
    extern uint8_t **gPlayerInfo;

    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void TextSetWindowJustification(uint32_t index, int32_t justification);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    struct Poly *poly;
    int32_t i;
    uint32_t color;

    if (item < 0)
        item = 5;
    else if ((uint32_t)item > 5)
        item = 0;
    if (item == 2 || item == 3 || item == 0 || (item == 4 && *(int32_t *)(gBriefings + 0xc) < 2)
        || (item == 1 && !WeaponNumAvailable((uint8_t *)gPlayerInfo)))
        iDrawInstructions(6, 10);
    else if (item == 4)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(0, 6);
    if (item != mCurItem) {
        if (mMenuModes[D_8014F974[mCurItem]].leave)
            mMenuModes[D_8014F974[mCurItem]].leave(D_8014F974[item]);
        TextSetStringIntensity(mMainMenuEntries[mCurItem].text[0], 0x6e, 0x82, 0xc8);
        color = 0x40c8826e;
    poly = (struct Poly *)(MenuGlobal_80117688 + 0x69d0) + mCurItem * 4;
        for (i = 3; i >= 0; i--)
            poly[i].rgbc = color;
        mCurItem = item;
        TextRemoveWindow(MenuGlobal_8014F6B0);
        TextRemoveWindow(MenuGlobal_8014F6BC);
        mMenuChangeTime = gSystemTick[0] + 10;
    }
    if (mCurItem == 0)
        TextSetWindowJustification(MenuGlobal_8014F6B0, 0);
    else
        TextSetWindowJustification(MenuGlobal_8014F6B0, -1);
    TextSetStringIntensity(mMainMenuEntries[mCurItem].text[0], 0xb4, 0xb4, 0xf0);
    color = 0x40f0b4b4;
    poly = (struct Poly *)(MenuGlobal_80117688 + 0x69d0) + mCurItem * 4;
    for (i = 3; i >= 0; i--)
        poly[i].rgbc = color;
    SysPlaySong(5, 2, 0, 0);
    iSetTargetRect(0x41, (mCurItem << 4) | 10, 0x5a, 0xb);
}

/* SF3 unit: menu_i_change_briefing | iChangeBriefing */
/* SF3 retail BIN/MENU.OVL +0x2964. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

void iChangeBriefing(int32_t item)
{
    extern int32_t *gBriefings;
    extern uint32_t mMenuChangeTime;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } mGenericMenuEntries[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[28];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void iMenuPopMenu(void);
    extern void TextRemoveString(SfAddress string);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t next = item + 1;
    if (next >= gBriefings[3]) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    if (mMenuChangeTime < gSystemTick[0]) {
        struct SF2MenuMode32 *mode;
        if (next <= 0)
            iMenuPopMenu();
        else
            mCurItem = item;
        mode = &mMenuModes[10];
        TextRemoveString(mGenericMenuEntries[mode->count - 1].strings[0]);
        mode->count = 1;
        mGenericMenuEntries[0].text = (SfAddress)&gBriefings[next + 4];
        mMenuChangeTime = gSystemTick[0] + 10;
        SysPlaySong(5, 2, 0, 0);
    }
    if (next == gBriefings[3] - 1)
        iDrawInstructions(4, 10);
    else if (next <= 0)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(1, 4);
}

/* SF3 unit: menu_i_change_query | iChangeQuery */
/* SF3 retail BIN/MENU.OVL +0x2ACC. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

void iChangeQuery(int32_t item)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mQueryMenuEntries[];
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    SfAddress *strings;
    if ((uint32_t)mQueryType < 2) {
        iSetTargetRect(0, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 2, 0, 0);
    strings = (SfAddress *)mQueryMenuEntries[1].string;
    if (item >= 2)
        item = 0;
    else if (item < 0)
        item = 1;
    TextSetStringIntensity(strings[mCurItem], 110, 130, 200);
    mCurItem = item;
    TextSetStringIntensity(strings[item], 180, 180, 240);
    iSetStandardTargetRect(TextStringRect(strings[mCurItem], 0));
}

/* SF3 unit: menu_i_change_map | iChangeMap */
#include <stdint.h>

/* SF3 retail BIN/MENU.OVL +0x2BD0 (1740 bytes): iChangeMap. Map screen item change: picks the next available
 * map marker in the requested direction, replaces the marker caption, positions the caption window and pointer
 * from the packed marker word, restores the previous marker quad and plays the menu sound. Ported from SF2. */
#define MAP_X(b) ((int32_t)((b) << 14) >> 22)
#define MAP_Y(b) ((int32_t)((b) << 6) >> 24)

void iChangeMap(int32_t item)
{
    struct MapList { int32_t count; uint32_t *items; int32_t check; int32_t (*current)(void); };
    extern int32_t MenuGlobal_8014F6C4;
    extern int16_t gSysInfo;
    extern const struct MapList menuLevelInfo_80146AF8[];
    extern int32_t mCurItem;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F6B0;
    extern uint8_t *gObjectives;
    extern char D_80146C80[];
    extern char *D_801500B8;
    extern char *D_801500BC;
    extern char *D_801500C0;
    extern uint32_t D_8014F884;
    extern int32_t MenuSource_8014FBB8;
    extern uint32_t iGetShownObjectives(void);
    extern void StreamSynchronous(void);
    extern void TextRemoveWindowNow(int32_t window);
    extern uint32_t strlen(const char *s);
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t TextAddString(int32_t window, char *text, int32_t a, uint8_t *font);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern int16_t *TextStringRect(int32_t string, int32_t mode);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    extern void iSetStandardTargetRect(int16_t *rect);
    extern void InterfacePlaceQuad(uint8_t *quad, int32_t a, uint32_t pos, int32_t b, int32_t c);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);

    char buf[80];
    const struct MapList *map;
    int32_t count;
    uint8_t *base;
    int32_t old;
    uint8_t *win;
    uint8_t *font;
    uint32_t *entry;
    uint32_t bits;
    int32_t mask;
    int32_t i;
    int32_t step;
    int32_t avail;
    char *name;
    char *prefix;
    uint16_t w;
    int32_t h;
    int32_t string;
    int16_t *rect;
    int16_t *r;
    int32_t x = 0;
    int32_t y = 0;
    int32_t x2;
    int32_t yy;
    uint8_t *quad;
    uint32_t pos;
    uint32_t e;

    if (!(MenuGlobal_8014F6C4 & 0x80)) {
        StreamSynchronous();
        return;
    }
    map = &menuLevelInfo_80146AF8[gSysInfo];
    count = map->count;
    if (count == 0)
        item = -1;
    old = mCurItem;
    base = MenuGlobal_80117688;
    if (item != -1) {
        mask = iGetShownObjectives();
        if (item < 0) {
            for (i = count - 1; i >= 0; i--) {
                if ((mask >> (map->items[i] & 0xf)) & 1) {
                    item = i;
                    break;
                }
            }
        } else if (item > count)
            item = -1;
        else {
            step = 1;
            if (item - old < 0)
                step = -1;
            for (i = old + step; i >= 0 && i < map->count; i += step) {
                if ((mask >> (map->items[i] & 0xf)) & 1) {
                    item = i;
                    break;
                }
            }
            if (i < 0 || i >= map->count)
                item = -1;
        }
    }
    if (mCurItem == item)
        return;
    TextRemoveWindowNow(MenuGlobal_8014F6B0);
    mCurItem = item;
    win = base + 0x6c40;
    font = base + 0x3e80;
    if (item >= 0) {
        entry = &map->items[item];
        bits = *entry;
        avail = 0;
        if (!(bits & 0xf0) || !map->check || ((bits >> 4) & 0xf) == map->current())
            avail = 1;
        if ((*entry & 0x3ffff00) != 0x1509c00 && avail)
            string = TextAddString(MenuGlobal_8014F6B0, *(char **)(gObjectives + (*entry & 0xf) * 4 + 0xa4), -1, font);
        else {
            name = *(char **)(gObjectives + (*entry & 0xf) * 4 + 0xa4);
            if ((*entry & 0x3ffff00) != 0x1509c00)
                prefix = D_801500C0;
            else
                prefix = D_801500BC;
            if (strlen(name) + strlen(prefix) + 3 >= 80)
                strlen(prefix);
            sprintf(buf, D_80146C80, prefix, name);
            string = TextAddString(MenuGlobal_8014F6B0, buf, -1, font);
            TextSetStringJustification(string, 0);
            r = TextStringRect(string, 0);
            w = r[2];
            h = r[3];
            *(uint32_t *)(win + 0x2c) = 0x04000400;
            *(uint32_t *)(win + 0x28) = 0x04000400;
            *(uint32_t *)(win + 0x14) = 0x04000400;
            *(uint32_t *)(win + 0x10) = 0x04000400;
            x = 0x9b - (int16_t)w / 2;
            y = 0x54 - h;
        }
    } else {
        avail = 1;
        entry = &D_8014F884;
        string = TextAddString(MenuGlobal_8014F6B0, D_801500B8, -1, font);
    }
    if (item < 0 || ((*entry & 0x3ffff00) != 0x1509c00 && avail)) {
        bits = *entry;
        if ((bits >> 26) & 2) {
            TextSetStringJustification(string, 1);
            x = MAP_X(bits) - 8;
            x2 = MAP_X(bits) - 14;
        } else {
            TextSetStringJustification(string, -1);
            x = MAP_X(bits) + 8;
            x2 = MAP_X(bits) + 16;
        }
        bits = *entry;
        if ((bits >> 26) & 1) {
            yy = MAP_Y(bits) + 8;
            y = MAP_Y(bits) + 11;
        } else {
            r = TextStringRect(string, 0);
            yy = MAP_Y(bits) - 8;
            y = MAP_Y(bits) - r[3] - 10;
        }
        *(uint32_t *)(win + 0x14) = *(uint32_t *)(win + 0x28) = (x & 0xffff) | (yy << 16);
        e = *entry;
        *(uint32_t *)(win + 0x2c) = (x2 & 0xffff) | (yy << 16);
        *(uint32_t *)(win + 0x10) = (MAP_X(e) & 0xffff) | (MAP_Y(e) << 16);
    }
    TextMoveString(string, x, y);
    rect = TextStringRect(string, 0);
    if (rect[0] < -0x9d) {
        x = rect[2] - 0x9e;
        TextMoveString(string, x, y);
        rect = TextStringRect(string, 0);
    } else if (rect[0] + rect[2] >= 0x9e) {
        x = 0x9e - rect[2];
        TextMoveString(string, x, y);
        rect = TextStringRect(string, 0);
    }
    iSetStandardTargetRect(rect);
    MenuSource_8014FBB8 = string;
    if (mCurItem >= 0) {
        quad = base + (mCurItem * 64 + 0x1dfcc);
        *(int16_t *)(quad + 4) = 0;
    }
    if (old >= 0) {
        entry = &map->items[old];
        bits = *entry;
        if ((bits & 0x3ffff00) != 0x1509c00
            && (!(bits & 0xf0) || !map->check || ((bits >> 4) & 0xf) == map->current())) {
            quad = base + (old * 64 + 0x1dfcc);
            *(uint32_t *)(quad + 0xc) = 0x28c08000;
            *(int16_t *)(quad + 4) = 1;
            pos = (MAP_X(*entry) & 0xffff) | (MAP_Y(*entry) << 16);
            InterfacePlaceQuad(quad, 0, pos, 1, 1);
            InterfacePlaceQuad(quad + 0x20, 0, pos, 2, 2);
        }
    }
    SysPlaySong(5, 2, 0, 0);
}

/* SF3 unit: menu_i_change_weapon | iChangeWeapon */
/* SF3 retail BIN/MENU.OVL +0x32A4: iChangeWeapon. Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iChangeWeapon, SF2 637040a). SF3 sprite records at MenuGlobal+0x1DCCC (SF2 +0x1CFF4), rounds-string font at +0x5760 (SF2 +0x4A58) and a 32-byte text buffer (SF2 24). Renamed SF2-address labels: D_801423FC->D_80146C34, D_8014B644->D_801500D4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014B1B4->MenuGlobal_8014FC44. */
/* iChangeWeapon: Weapon-select change handler: hides the current item's sprite if shown, runs the generic change step and redraws instructions; unless the direction is 0x7F, re-adds the sprite for the newly selected weapon and either builds/updates the persistent rounds string (weapons whose gWeaponInfo byte +0xD is set) or clears and removes it. */
void iChangeWeapon(int32_t direction)
{
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t mCurItem;
    extern uint32_t gPlayerInfo;
    extern uint8_t gWeaponInfo[][36];
    extern int32_t MenuGlobal_8014FC44[];
    extern char *D_801500D4;
    extern char D_80146C34[];
    extern void iChangeGeneric(int32_t direction);
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t MenuFunction_01F44(int32_t item);
    extern void WeaponMakeRoundsString(uint32_t player, int32_t weapon, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextRemoveString(int32_t string);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint8_t **base = MenuGlobal_80117688;
    uint8_t *sprites = *base + 0x1dccc;
    uint32_t player = gPlayerInfo;
    int32_t weapon;
    void *font;
    char text[32];

    if (*(int32_t *)(sprites + mCurItem * 44 + 0x28) != 0)
        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    iChangeGeneric(direction);
    iDrawInstructions(0, 4);
    if (direction == 0x7f)
        return;
    weapon = MenuFunction_01F44(mCurItem);
    EGSDisplayAddSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    if (gWeaponInfo[weapon][0xd] != 0) {
        int32_t *handle;
        font = *base + 0x5760;
        strcpy(text, D_801500D4);
        WeaponMakeRoundsString(player, weapon, text + 6);
        handle = MenuGlobal_8014FC44;
        if (*handle != -1) {
            *handle = TextReplaceString(*handle, text);
        } else {
            *handle = TextAddPersistentString(text, font, 0x31, -0x54);
            TextSetStringIntensity(*handle, 110, 130, 200);
        }
    } else {
        int32_t *handle = MenuGlobal_8014FC44;
        if (*handle != -1) {
            int32_t string = *handle;
            *handle = -1;
            TextRemoveString(TextReplaceString(string, D_80146C34));
        }
    }
}

/* SF3 unit: menu_i_remove_maps | iRemoveMaps */
/* SF3 retail BIN/MENU.OVL +0x34BC: iRemoveMaps (444 bytes). The assembler pads its .text to 448 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iRemoveMaps: SF3 port of SF2 src/recovered/overlay_sweep_round6.c (sf_func_80145268, SF2 MENU +0x3118, 444 bytes): waits for streaming if the map is still loading, deletes the two map sprites, the player marker and frame polygons and the quads of the eleven map markers, resets the six main-menu string intensities, clears the target rectangle and restores the plasma palette. The map markers are modelled as an array of 64-byte records (two 32-byte quads) in the menu work area; SF3 moves the block by +0xCD8 and has 11 markers. Testing the marker through (base->pq + i)->active and deleting &base->pq[i] reproduces retail's two address forms without any computed byte offsets. */
void iRemoveMaps(void)
{
    struct MenuSpr { uint8_t d[0x28]; int32_t active; };
    struct MenuPq { int32_t active; uint8_t d[0x1C]; uint8_t poly2[0x20]; }; /* one map marker: two 32-byte quads */
    struct MenuBlk {
        uint8_t p0[0x6C40];
        uint8_t polyA[0x18];
        uint8_t polyB[0x1DC74 - 0x6C58];
        struct MenuSpr spr[2];
        uint8_t p1[0x1DF8C - 0x1DCCC];
        int32_t polyC[8];
        int32_t polyD[8];
        struct MenuPq pq[11];
    };
    extern int32_t D_8014FC68[];
    extern struct MenuBlk *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F6C4;
    extern uint8_t D_80146978[];
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iSetTargetRect(int32_t, int32_t, int32_t, int32_t);
    extern void PlasmaInitPalette(int32_t, void *);
    struct MenuBlk *base;
    SfAddress cam;
    int32_t i;
    uint32_t j;

    base = MenuGlobal_80117688;
    cam = gTextCamera;
    if (!(MenuGlobal_8014F6C4 & 0x80)) {
        StreamSynchronous();
    }
    for (i = 0; i < 2; i++) {
        if (base->spr[i].active != 0) {
            EGSDisplayDeleteSprite((uint8_t *)cam, (uint8_t *)&base->spr[i]);
        }
    }
    if (base->polyC[0] != 0) {
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyC);
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyD);
        EGSDisplayDeletePoly(cam, base->polyA);
        EGSDisplayDeletePoly(cam, base->polyB);
    }
    for (i = 0; i < 11; i++) {
        if ((base->pq + i)->active != 0) {
            EGSDisplayDeletePoly(cam, (uint8_t *)&base->pq[i]);
            EGSDisplayDeletePoly(cam, base->pq[i].poly2);
        }
    }
    for (j = 0; j < 6; j++) {
        TextSetStringIntensity(D_8014FC68[j], 0x6E, 0x82, 0xC8);
    }
    iSetTargetRect(0, 0, 0, 0);
    PlasmaInitPalette(4, D_80146978);
}

/* SF3 unit: menu_i_leave_centering | iLeaveCentering */
/* SF3 retail BIN/MENU.OVL +0x3678: iLeaveCentering (288 bytes; the 288-byte .text is exactly the retail allocation). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iLeaveCentering, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). Renamed SF2-address labels: D_8014B1D8->D_8014FC68, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666. */
/* iLeaveCentering: Leaves the screen-centering menu: deletes the centering poly from the text camera, resets the six centering strings' intensities (the last one highlighted), shifts POSITION by the change between the old and new screen offset, stores the new offset and clears bit 0 of MenuGlobal_80123666. */
void iLeaveCentering(void)
{
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t D_8014FC68[];
    extern uint16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80123666;
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint32_t i;
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80117688 + 0x1E290);
    for (i = 0; i < 6; i++) {
        if (i == 5)
            TextSetStringIntensity(D_8014FC68[i], 180, 180, 240);
        else
            TextSetStringIntensity(D_8014FC68[i], 110, 130, 200);
    }
    POSITION[0] -= gScreenOffset[0] - mCurItem[0];
    POSITION[1] -= gScreenOffset[1] - mCurItem[1];
    gScreenOffset[0] = mCurItem[0];
    gScreenOffset[1] = mCurItem[1];
    MenuGlobal_80123666 &= 0xfffe;
}

/* SF3 unit: menu_i_leave_weapon | iLeaveWeapon */
/* SF3 retail BIN/MENU.OVL +0x3798: iLeaveWeapon. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round102.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
/* SF3 offset 0x1DCCC replaces SF2 0x1CFF4. */
#include "sf2/recovered.h"

void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014F6C4;
    extern SfAddress MenuGlobal_80117688;
    extern SfAddress MenuGlobal_80122720;
    extern void MenuCallee_800A6BA0(void);
    extern void MenuCallee_80012918(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014F6C4 & 0x40)) {
        MenuCallee_800A6BA0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80117688 + 0x1DCCC);
    first = MenuGlobal_80122720;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_80012918(first, entry);
        }
    }
}

/* SF3 unit: menu_function_03834 | MenuFunction_03834 */
/* SF3 USA retail BIN/MENU.OVL +0x3834..+0x3858 (36 bytes).
 * MENU +0x91E8 contains the real entry pointer. The former 16-byte
 * PlayerClearNoFallFlag overlay credit at +0x3848 was this routine's
 * conditional store tail, with no independent static entry reference.
 * The separate MAIN PlayerClearNoFallFlag remains a distinct function.
 * This routine's original name is unknown; its signed-byte sentinel
 * check and complete extent are reconstructed from actual retail code.
 */
#include <stdint.h>

extern int8_t gLanguage;

void MenuFunction_03834(void)
{
    if (gLanguage == -1)
        gLanguage = 0;
}

/* SF3 unit: menu_menu_option_from_index_3858 | MenuFunction_038D4 MenuOptionFromIndex_3858 */
/* SF3 retail BIN/MENU.OVL +0x3858 and +0x38D4 (one 352-byte .text). Names are guesses.
 * +0x3858 maps a visible-entry index to one of
 * three option ids enabled by bits 0..2 of a flag word (-1 when none). */
#include "sf2/recovered.h"

extern uint32_t menuOptionFlags_801223F4;

int32_t MenuOptionFromIndex_3858(int32_t index)
{
    if (menuOptionFlags_801223F4 & 1) {
        if (index == 0) {
            return 0;
        }
        index--;
    }
    if (menuOptionFlags_801223F4 & 2) {
        if (index == 0) {
            return 1;
        }
        index--;
    }
    if (menuOptionFlags_801223F4 & 4) {
        if (index == 0) {
            return 2;
        }
    }
    return -1;
}

/* +0x38D4: same instruction shape as MENU2 MenuFunction_03814 (menu2_function_03814.c).
 * Redraws the current entry around a value change and refreshes the instruction bar. */
typedef struct MenuEntry { int32_t type; void *text; int32_t extra; } MenuEntry;
extern int32_t menuCount_8014F9A4;
extern int32_t menuCurrent_8014F6C0;
extern MenuEntry menuEntries_8014FC88[];
extern uint8_t menuActivated_801223E4;
extern void MenuCallee_80148210(MenuEntry *entry, int32_t state, int32_t mode);
extern void MenuCallee_80148E54(int32_t value);
extern void iDrawInstructions(int32_t a, int32_t b);

void MenuFunction_038D4(int32_t value)
{
    if (menuCount_8014F9A4 > 0) {
        if (!MenuOptionFromIndex_3858(menuCurrent_8014F6C0))
            MenuCallee_80148210(&menuEntries_8014FC88[menuCurrent_8014F6C0], menuActivated_801223E4, 0);
        MenuCallee_80148E54(value);
        if (!MenuOptionFromIndex_3858(menuCurrent_8014F6C0)) {
            MenuCallee_80148210(&menuEntries_8014FC88[menuCurrent_8014F6C0], menuActivated_801223E4, 1);
            iDrawInstructions(4, 10);
        } else {
            iDrawInstructions(0, 4);
        }
    } else {
        iDrawInstructions(4, 10);
    }
}

/* SF3 unit: menu_menu_activate_current_39b8 | MenuActivateCurrent_39B8 */
/* SF3 retail BIN/MENU.OVL +0x39B8. Name is a guess: activates the current menu entry when
 * its type is 2 or 3. */
#include "sf2/recovered.h"

extern int32_t menuCurrent_8014F6C0;
extern uint8_t menuEntries_8014FC88[];
extern uint8_t menuActivated_801223E4;
extern void MenuCallee_80148210(uint8_t *entry, int32_t value, int32_t option);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern int32_t MenuOptionFromIndex_3858(int32_t index);

int32_t MenuActivateCurrent_39B8(void)
{
    uint8_t *entry = menuEntries_8014FC88 + menuCurrent_8014F6C0 * 12;
    if ((uint32_t)(*(int32_t *)entry - 2) < 2) {
        MenuCallee_80148210(entry, 1, 1);
        SysPlaySong(5, 2, 0, 0);
        if (MenuOptionFromIndex_3858(menuCurrent_8014F6C0) == 0) {
            menuActivated_801223E4 = 1;
        }
        return 1;
    }
    return 0;
}

/* SF3 unit: menu_i_menu_set_option | MenuDeactivateCurrent_3A50 iMenuSetOption */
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

/* iMenuSetOption (SF2 twin): sound options item handler - deselects the current volume slider or redraws the stereo item, runs the generic item change and instruction line, then selects the new slider and plays its preview or redraws the stereo item. Renamed labels: MenuFunction_03AB4->MenuPauseAudio_3E1C, MenuGlobal_80114920->MenuGlobal_80117688. */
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
    extern void iMenuVolumeSfx(void);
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
            iMenuVolumeSfx();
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

/* SF3 unit: menu_menu_timed_ambient_sound_3d00 | iMenuVolumeSfx */
/* SF3 retail BIN/MENU.OVL +0x3D00. Name is a guess: plays a timed positional sound at the
 * player and re-arms its timer (+native random 2), then resumes paused audio if needed. */
#include "sf2/recovered.h"

extern uint8_t *menuState_80117688;
extern uint8_t *menuPlayerActor_8012D79C;
extern uint32_t menuTicks_801223B8;
extern void MenuCallee_8008FFC4(int32_t value);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, SfOffset4 *position);
extern int32_t MenuNative_800681E0(int32_t range);
extern uint8_t MenuCallee_80090028(void);
extern void MenuNative_800907A4(void);

void iMenuVolumeSfx(void)
{
    uint32_t *timer = (uint32_t *)(menuState_80117688 + 0x1E28C);
    MenuCallee_8008FFC4(0);
    if (*timer <= menuTicks_801223B8) {
        SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
        SysPlaySong(1, 27, 0, &position);
        *timer = menuTicks_801223B8 + MenuNative_800681E0(2);
    }
    if (MenuCallee_80090028()) {
        MenuNative_800907A4();
    }
}


/* SF3 unit: menu_menu_pause_audio_3e1c | MenuPauseAudio_3E1C */
/* SF3 retail BIN/MENU.OVL +0x3E1C. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void MenuCallee_8008FFC4(int32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_8008FCD8(int32_t a, int32_t b);
extern void MenuCallee_80090408(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);

void MenuPauseAudio_3E1C(void)
{
    MenuCallee_8008FFC4(0);
    SysPauseXA(2);
    if (!MenuCallee_80090028()) {
        MenuCallee_8008FCD8(1, 27);
        MenuCallee_80090408(0, 0, 0, 0, 80);
    }
}


/* SF3 unit: menu_i_menu_option_volume_change | iMenuOptionVolumeChange */
/* SF3 retail BIN/MENU.OVL +0x3E7C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT).
 * SF3 places the volume sliders at interface offset 0x6C74 (SF2: 0x5F9C). */
#include "sf2/recovered.h"

void iMenuOptionVolumeChange(int32_t delta)
{
    extern int32_t mCurItem;
    extern uint8_t gInterface[];
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void iMenuChangeSlider(uint8_t *widget, int32_t amount);
    extern void iMenuVolumeXA(void);
    int32_t channel = mCurItem - 4;
    int16_t volume = SysSoundGetMasterVolume(channel) + delta;
    uint8_t *sliders;
    if (volume <= 0)
        volume = 1;
    if (volume >= 128)
        volume = 127;
    SysSoundSetMasterVolume(channel, volume);
    sliders = (uint8_t *)(*(SfAddress *)(gInterface + 0x21c) + 0x6c74);
    iMenuChangeSlider(sliders + channel * 112, volume);
    if (channel == 2 && !(uint8_t)SysSoundIsXAPlaying())
        iMenuVolumeXA();
}

/* SF3 unit: menu_i_menu_option_change | iMenuOptionChange */
/* SF3 retail BIN/MENU.OVL +0x3F4C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

int32_t iMenuOptionChange(int32_t direction)
{
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mOptionMenuEntries[];
    extern void iMenuOptionVolumeChange(int32_t direction);
    extern void iMenuVolumeSfx(void);
    extern void iMenuVolumeMusic(void);
    extern void iMenuVolumeXA(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected);
    struct SF2MenuEntry12 *entry = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeSfx();
        return 1;
    case 5:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeMusic();
        return 1;
    case 6:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeXA();
        return 1;
    case 7:
        SysPlaySong(5, 2, 0, 0);
        direction = direction > 0;
        SysSoundSetStereoFlag(direction);
        iMenuSetOnOffItem(entry, direction, 1);
        return 1;
    }
    return 0;
}

/* SF3 unit: menu_i_menu_set_controller | iMenuSetController */
/* SF3 retail BIN/MENU.OVL +0x4050: iMenuSetController. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuSetController, SF2 637040a). SF3 reads the gobj joystick field at +0xF4 (SF2 +0xDC); its 15-entry jump table is checked at 0x80146C88. Renamed SF2-address labels: D_8012A90D->D_8012DB4D, D_8014AE0C->D_8014F894. */
/* iMenuSetController: Controller options page handler: dims the previously selected item (on/off items for vibration, the player's stick setting and D_8012DB4D, intensity changes for the button rows), remaps the incoming selection (13 wraps back to 26-current, page wrap between items 5 and 14 when MenuFunction_04014 reports the long list, 4 maps to 8-current), selects it with iChangeGeneric, draws the matching instructions, then highlights the new item. */
void iMenuSetController(int32_t button)
{
    struct MenuText { int32_t string0; int32_t string1; int32_t string2; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t mCurItem;
    extern struct MenuItem D_8014F894[];
    extern uint8_t D_8012DB4D;
    extern uint8_t **gPlayerInfo;
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int32_t MenuFunction_04014(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    struct MenuItem *item = &D_8014F894[mCurItem];
    int32_t which;

    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 0);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012DB4D, 0);
        break;
    case 14:
        TextSetStringIntensity(item->text->string2, 0x6e, 0x82, 0xc8);
    default:
        TextSetStringIntensity(item->text->string1, 0x6e, 0x82, 0xc8);
        break;
    }
    if (button == 13)
        button = 26 - mCurItem;
    else if (MenuFunction_04014()) {
        if (button < 5)
            button = 14;
        else if (button >= 15)
            button = 5;
    } else if (button == 4)
        button = 8 - mCurItem;
    iChangeGeneric(button);
    if (mCurItem == 14)
        which = 0;
    else if (mCurItem >= 5)
        which = 7;
    else
        which = 4;
    iDrawInstructions(which, 10);
    item = &D_8014F894[mCurItem];
    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 1);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 1);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012DB4D, 1);
        break;
    case 4:
        break;
    case 14:
        TextSetStringIntensity(item->text->string0, 0xf0, 0x8c, 0x8c);
        break;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        TextSetStringIntensity(item->text->string1, 0xb4, 0xb4, 0xf0);
        break;
    }
}

/* SF3 unit: menu_function_04e18 | MenuFunction_04E18 */
#include <stdint.h>

/* SF3 retail BIN/MENU.OVL +0x4E18 (916 bytes): MenuFunction_04E18. Placeholder offset name. Builds the
 * cheat/extras menu entry list from gCheatModeFlags: fixed entries per flag, two concatenated caption strings
 * (trailing separator trimmed) and the hard-difficulty entries, then stores the entry count. */
void MenuFunction_04E18(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern uint32_t gCheatModeFlags;
    extern Ent D_8014FC88[];
    extern int32_t D_8014F9A4;
    extern char D_8014FE78[];
    extern char D_8014FF18[];
    extern uint8_t gDifficultyHard;
    extern uint8_t D_80146C34[];
    extern uint8_t gStringTable[];
    extern uint8_t D_8014FB90[];
    extern uint8_t D_8014FB94[];
    extern uint8_t D_8014FB98[];
    extern uint8_t D_801500E0[];
    extern uint8_t D_801500E4[];
    extern uint8_t D_801500E8[];
    extern uint8_t D_801500EC[];
    extern uint8_t D_801500FC[];
    extern char *D_80150100;
    extern char *D_80150104;
    extern char *D_80150108;
    extern char *D_8015010C;
    extern char *D_80150110;
    extern char *D_80150114;
    extern char *D_80150118;
    extern char *D_8015011C;
    extern char *D_80150120;
    extern char *D_80150124;
    extern uint8_t D_80150128[];
    extern char *strcat(char *dst, const char *src);
    extern uint32_t strlen(const char *s);
    Ent *e = D_8014FC88;

    if (gCheatModeFlags & 1) {
        e->a = 3;
        e->b = D_801500E0;
        e++;
    }
    if (gCheatModeFlags & 2) {
        e->a = 0;
        e->b = D_801500E4;
        e++;
    }
    if (gCheatModeFlags & 4) {
        e->a = 0;
        e->b = D_801500E8;
        e++;
    }
    if (gCheatModeFlags & 0x8000) {
        e->a = 0;
        e->b = D_801500EC;
        e++;
        e->a = 1;
        e->b = D_8014FB90;
        e++;
    }
    D_8014FE78[0] = 0;
    if (gCheatModeFlags & 0x20)
        strcat(D_8014FE78, D_80150100);
    if (gCheatModeFlags & 0x40)
        strcat(D_8014FE78, D_80150104);
    if (gCheatModeFlags & 0x80)
        strcat(D_8014FE78, D_80150108);
    if (gCheatModeFlags & 0x100)
        strcat(D_8014FE78, D_8015010C);
    if (gCheatModeFlags & 0x200)
        strcat(D_8014FE78, D_80150110);
    if (D_8014FE78[0]) {
        e->a = 0;
        e->b = D_801500FC;
        e++;
        e->a = 1;
        D_8014FE78[strlen(D_8014FE78) - 2] = 0;
        e->b = D_8014FB94;
        e++;
    }
    D_8014FF18[0] = 0;
    if (gCheatModeFlags & 0x400)
        strcat(D_8014FF18, D_80150114);
    if (gCheatModeFlags & 0x800)
        strcat(D_8014FF18, D_80150118);
    if (gCheatModeFlags & 0x1000)
        strcat(D_8014FF18, D_8015011C);
    if (gCheatModeFlags & 0x2000)
        strcat(D_8014FF18, D_80150120);
    if (gCheatModeFlags & 0x4000)
        strcat(D_8014FF18, D_80150124);
    if (D_8014FF18[0]) {
        e->a = 0;
        e->b = D_80150128;
        e++;
        e->a = 1;
        D_8014FF18[strlen(D_8014FF18) - 2] = 0;
        e->b = D_8014FB98;
        e++;
    }
    if (gDifficultyHard) {
        e->a = 0;
        e->b = D_80146C34;
        e++;
        e->a = 0;
        e->b = gStringTable;
        e++;
    }
    D_8014F9A4 = e - D_8014FC88;
}

/* SF3 unit: menu_pending_state | MenuSetPendingStateIfActive */
#include "sf3/recovered.h"

/* The original symbol names and data owners remain unverified. */
extern uint32_t menuActive;
extern uint32_t menuPendingState;

void MenuSetPendingStateIfActive(void)
{
    if (menuActive)
        menuPendingState = 10;
}

/* SF3 unit: menu_menu_function_05500 | MenuFunction_05500 iSetupWeapon iWeaponLoader */
/* SF3 retail BIN/MENU.OVL +0x56CC: MenuFunction_05500. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round75.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede MenuFunction_05500 (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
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
    extern int32_t MenuFunction_01F44(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void MenuFunction_00F2C(int32_t count, uint8_t *dst, uint8_t *src);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    uint8_t *base = MenuGlobal_80117688;
    uint8_t *buffer = base + 0x6c74;
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 40) {
        sprite = base + 0x1dccc + index * 44;
        first = MenuFunction_01F44(0);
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
            id = MenuFunction_01F44(index);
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
        EGSMiscMemcpy(base + 0xc20, buffer, 0xbb8);
        MenuFunction_00F2C(0x28, base + 0x3b00, base + 0xc20);
        MenuGlobal_8014F6C4 |= 0x40;
    }
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05284, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift). Name from the SF2 SYPHON.MAP (iSetupWeapon). Renamed SF2-address labels: D_801424F4->D_80146D14, D_801471E8->iWeaponLoader, D_8014AC48->D_8014F6C8, D_8014AFBC->D_8014FA44, D_8014B4E8->D_8014FF70, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F6C4, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupWeapon: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014FBB8 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader iWeaponLoader as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void iSetupWeapon(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014FBB8[];
    extern uint8_t *gUseMsgs[][4];
    extern struct { uint8_t pad[0x1c]; uint8_t msg; uint8_t rest[7]; } gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F6C4;
    extern uint32_t D_8014F6C8;
    extern int32_t D_8014FA44;
    extern uint8_t D_8014FF70[];
    extern char D_80146D14[];
    extern int32_t WeaponGetNextID(uint8_t *gobj, int32_t id);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iWeaponLoader(uint32_t index);
    uint8_t *player = gPlayerInfo;
    Ent *e = mGenericMenuEntries;
    int32_t first;
    int32_t id;
    int32_t i;
    int32_t ok;
    uint8_t *sprite;
    char name[20];

    first = WeaponGetNextID(player, 0);
    id = first;
    if (WeaponNumAvailable(player)) {
        do {
            e->a = 0;
            e->b = gUseMsgs[gWeaponInfo[id].msg];
            e->c = &MenuSource_8014FBB8[id];
            e++;
            id = WeaponGetNextID(player, id);
        } while (id != first);
        D_8014FA44 = e - mGenericMenuEntries;
        if (!(MenuGlobal_8014F6C4 & 0x40)) {
            sprite = MenuGlobal_80117688 + 0x1dccc;
            D_8014F6C8 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014F6C4 &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80117688 + 0x6c74), 0x17000, 0, (SfAddress)iWeaponLoader);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_80146D14, (SfAddress)(MenuGlobal_80117688 + 0x6c74), 0x17000, -1, (SfAddress)iWeaponLoader))
            MenuGlobal_8014F6C4 |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014FF70;
        mGenericMenuEntries[0].c = MenuSource_8014FBB8;
        D_8014FA44 = 1;
    }
}

void MenuFunction_05500(void)
{
    extern SfAddress menuPool_80122720;
    extern SfAddress menuBase_80117688;
    extern uint32_t menuFlags_8014F6C4;
    extern SfAddress MenuCallee_80026460(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80149520(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80117688;
    uint8_t *source = base + 0x1DC74;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80026460((uint8_t *)(uintptr_t)menuPool_80122720 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_80122720 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + 0x1DC9C) = first;
    second = MenuCallee_80026460(pool2, source2);
    flags = menuFlags_8014F6C4;
    *(SfAddress *)(base + 0x1DCC8) = second;
    menuFlags_8014F6C4 = flags | 0x80;
    MenuCallee_80149520(-1);
}

/* SF3 unit: menu_setup_sprite_pair | MenuSetupSpritePair */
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

    work[0] = base + 27764;
    sprite = (MenuSprite44 *)((uint8_t *)(uintptr_t)base + (index * 88 + 0x1DC74));
    EGSTextureCreate(work, base);
    EGSTextureCreateSprite(work, sprite, 0, 0, 0, 0);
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

/* SF3 unit: menu_preinitialize_map | iPreinitializeMap */
/* US retail MENU +0x587C. */
#define MAP_TEXT_COUNT 6
#define MAP_STREAM_CAPACITY 0x17000
#include "menu_map_initializer.inc"

/* SF3 unit: menu_i_setup_objectives | MenuFunction_063C0 iSetupObjectives iSetupParameters */
/* SF3 retail BIN/MENU.OVL +0x5EDC..+0x644C: iSetupObjectives (744 bytes), iSetupParameters (508) and MenuFunction_063C0 (140), linked as one 1,392-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05C94, SF2 637040a). SF3 objective arrays have 11 entries, so the name words start at gObjectives+0xA4 (SF2 +0x98). Renamed SF2-address labels: D_8014AFFC->D_8014FA84, D_8014B4E8->D_8014FF70, D_8014B610->D_8015009C, D_8014B614->D_801500A0, D_8014B618->D_801500A4, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupObjectives: Objectives menu list builder. Writes a header entry (D_8015009C) into mGenericMenuEntries, then three passes over gObjectives' active bits: open objectives (active, not done, not failed), completed ones (active and done, not failed; a D_801500A0 header before the first) and failed ones (active and failed; a D_801500A4 header before the first). Each objective entry points at its name word at gObjectives+0x98+i*4 and takes two MenuSource words. If nothing was added, a D_8014FF70 placeholder is used. The entry count is stored in D_8014FA84. */
void iSetupObjectives(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    typedef struct { int32_t count; uint32_t done; uint32_t failed; uint32_t active; uint8_t pad[0x94]; uint32_t names[1]; } Obj;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014FBB8[];
    extern Obj *gObjectives;
    extern uint8_t D_8015009C[];
    extern uint8_t D_801500A0[];
    extern uint8_t D_801500A4[];
    extern uint8_t D_8014FF70[];
    extern int32_t D_8014FA84;
    Ent *e = mGenericMenuEntries;
    int32_t *src = MenuSource_8014FBB8;
    int32_t i;
    int32_t n;

    mGenericMenuEntries[0].a = 0;
    mGenericMenuEntries[0].c = src++;
    mGenericMenuEntries[0].b = D_8015009C;
    e++;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && !(gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_801500A0;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_801500A4;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->a = 1;
        e++;
        mGenericMenuEntries[1].b = D_8014FF70;
        mGenericMenuEntries[1].c = src;
    }
    D_8014FA84 = e - mGenericMenuEntries;
}

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (iSetupParameters, SF2 branch claude/sf2-match-ovl 87b658e). Objective message table at gObjectives+0xF0 (SF2 +0xE0). Renamed labels: D_8014B01C->D_8014FAA4, D_8014B4E8->D_8014FF70, D_8014B61C->D_801500A8, D_8014B620->D_801500AC, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupParameters: Builds the generic menu entry list for the mission parameters page: a header entry, one entry per active incomplete objective, a second header plus one entry per completed objective, and a fallback entry when there are no objectives; stores the entry count. */
void iSetupParameters(void)
{
    struct Entry { int32_t type; void *text; void *data; };
    extern struct Entry mGenericMenuEntries[];
    extern uint8_t MenuSource_8014FBB8[];
    extern uint8_t *gObjectives;
    extern char *D_801500A8;
    extern char *D_801500AC;
    extern char *D_8014FF70;
    extern int32_t D_8014FAA4;
    struct Entry *e = mGenericMenuEntries;
    uint8_t *src = MenuSource_8014FBB8;
    int32_t i;
    int32_t n;

    e->type = 0;
    e->text = &D_801500A8;
    e->data = src;
    src += 4;
    e++;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && !(*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            e->type = 1;
            e->text = (char **)(gObjectives + 0xf0) + i;
            e->data = src;
            src += 8;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && (*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            if (n == 0) {
                e->type = 0;
                e->text = &D_801500AC;
                e->data = src;
                src += 4;
                e++;
            }
            e->type = 1;
            e->text = (char **)(gObjectives + 0xf0) + i;
            e->data = src;
            src += 8;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->type = 1;
        e->text = &D_8014FF70;
        e->data = src;
        e++;
    }
    D_8014FAA4 = e - mGenericMenuEntries;
}

/* SF3 MENU +0x63C0: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_06178) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the menu-global flag at +16000 (SF2: +13672).
 * Renamed SF2-address labels: D_8014B03C->D_8014FAC4, MenuGlobal_80114920->MenuGlobal_80117688, MenuSource_8014B128->MenuSource_8014FBB8. */

/* MenuFunction_063C0: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
void MenuFunction_063C0(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014FBB8[];
    extern int32_t D_8014FAC4;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80117688 + 16000) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014FBB8[i];
        }
        m[3].c = &MenuSource_8014FBB8[3];
        m[3].a = 0;
        D_8014FAC4 = 4;
        m[3].b = &gBriefings[4];
    }
}

/* SF3 unit: menu_menu_pick_level_string_6618 | MenuPickLevelString_6618 iSetupCentering */
/* SF3 retail BIN/MENU.OVL +0x6618. Name is a guess: selects one of two strings depending on
 * whether the current level's 16-byte info entry is enabled (optional check callback). */
#include "sf2/recovered.h"

/* iSetupCentering (MENU +0x644C, 460 bytes) is grouped with MenuPickLevelString_6618 (148 bytes): the 608-byte .text is exactly the retail allocation 0x644C-0x66AC. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_06204, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). Menu font at MenuGlobal+16000 (SF2 +13672). Name from the SF2 SYPHON.MAP (iSetupCentering, 460 bytes). Renamed SF2-address labels: D_8014B1D8->D_8014FC68, D_8014B634->D_801500C4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014B1B4->MenuGlobal_8014FC44. */
/* iSetupCentering: Enters screen centering: switches interface mode, clears instructions, dims the six centering strings, adds a persistent prompt string and builds a Poly4F backdrop 5x4 pixels around its rectangle, marks the poly semi-transparent and adds it to the text camera, then saves the string handle and the current screen offset and sets bit 0 of MenuGlobal_80123666. Counterpart of iLeaveCentering. */
void iSetupCentering(void)
{
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t D_8014FC68[];
    extern char *D_801500C4;
    extern int32_t MenuGlobal_8014FC44;
    extern uint16_t gScreenOffset[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80123666;
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int16_t *TextStringRect(int32_t string, int32_t mode);
    uint32_t i;
    int32_t string;
    int16_t *rect;
    uint8_t **menu;
    uint8_t *base;
    uint8_t *poly;

    InterfaceSetMode(0, 1);
    iDrawInstructions(10, 10);
    for (i = 0; i < 6; i++)
        TextSetStringIntensity(D_8014FC68[i], 0, 0, 0);
    menu = MenuGlobal_80117688;
    string = TextAddPersistentString(D_801500C4, *menu + 0x3E80, 0, 0);
    TextSetStringJustification(string, 0);
    TextSetStringIntensity(string, 130, 160, 200);
    rect = TextStringRect(string, 0);
    base = *menu;
    poly = base + 0x1e290;
    EGSDisplayBuildPoly4F(poly, 0,
        ((rect[0] - 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] - 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16));
    base[0x1e29f] |= 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, poly);
    MenuGlobal_8014FC44 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80123666 |= 1;
}

typedef struct MenuLevelInfo16View {
    int32_t unknown_00;
    int32_t unknown_04;
    int32_t enabled;
    int32_t (*check)(void);
} MenuLevelInfo16View;

extern int16_t menuLevel_8012E2C4;
extern MenuLevelInfo16View menuLevelInfo_80146AF8[];
extern uint8_t menuStringA_801500B0[];
extern uint8_t menuStringB_801500B4[];
extern uint8_t *menuString_8014F88C;

void MenuPickLevelString_6618(void)
{
    MenuLevelInfo16View *info = &menuLevelInfo_80146AF8[menuLevel_8012E2C4];
    uint8_t *text;
    int32_t ok;
    if (menuLevel_8012E2C4 < 19) {
        if (info->enabled) {
            ok = 1;
            if (info->check) {
                ok = info->check();
            }
        } else {
            ok = 0;
        }
        if (ok) {
            text = menuStringA_801500B0;
            goto done;
        }
    }
    text = menuStringB_801500B4;
done:
    menuString_8014F88C = text;
}

/* SF3 unit: menu_function_066ac | MenuFunction_066AC iInitializeOption */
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

/* SF3 unit: menu_i_initialize_level | iInitializeLevel */
/* SF3 retail BIN/MENU.OVL +0x684C: iInitializeLevel. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round107.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iInitializeLevel(void)
{
    typedef struct MenuLevelEntry { SfAddress flag, first, second; } MenuLevelEntry;
    extern MenuLevelEntry MenuTable_8014FD18;
    extern uint32_t MenuSource_8014FBB8;
    extern uint32_t MenuSource_8013C3B8;
    extern int16_t MenuShort_8012E2C4;
    extern int32_t MenuGlobal_8014F6C0;
    MenuLevelEntry *entry;
    uint32_t *first;
    uint32_t *second;
    int32_t index;
    entry = &MenuTable_8014FD18;
    index = 0;
    second = &MenuSource_8014FBB8;
    first = &MenuSource_8013C3B8;
    do {
        entry->flag = 0;
        entry->first = (SfAddress)(uintptr_t)first;
        entry->second = (SfAddress)(uintptr_t)second;
        entry++;
        second++;
        index++;
        first++;
    } while (index < 19);
    MenuGlobal_8014F6C0 = MenuShort_8012E2C4;
}

/* SF3 unit: menu_i_initialize_controller | iInitializeController */
/* SF3 retail BIN/MENU.OVL +0x68AC: iInitializeController. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iInitializeController, SF2 637040a). SF3 reads the gobj joystick field at +0xF4 (SF2 +0xDC). Renamed SF2-address labels: D_8012A90D->D_8012DB4D, D_8014AE0C->D_8014F894, D_8014B0E0->D_8014FB68, D_8014B638->D_801500C8. */
/* iInitializeController: Initializes the controller options page: copies the nine gJoyMap entries into the menu's button map, refreshes the configuration-name string, sets the vibration, player-flag and D_8012DB4D on/off items, and replaces the text for each mapped button item with its gButtonStrings label. One local register-variable hint (documented in source, no instructions emitted) reproduces retail's s0/s1 assignment in the second loop. */
void iInitializeController(void)
{
    struct MenuText { int32_t unk0; int32_t string; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t gJoyMap[];
    extern uint8_t D_8014FB68[];
    extern struct MenuItem D_8014F894[];
    extern char *D_801500C8[];
    extern char *gButtonStrings[];
    extern uint8_t D_8012DB4D;
    extern uint8_t **gPlayerInfo;
    extern int32_t MenuFunction_03FB0(void);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    int32_t i;
    int32_t string;
    char **buttons;
    struct MenuItem *item;

    for (i = 0; i < 9; i++)
        D_8014FB68[i] = gJoyMap[i];
    string = MenuFunction_03FB0();
    item = D_8014F894;
    D_8014F894[3].text->string = TextReplaceString(D_8014F894[3].text->string, D_801500C8[string]);
    iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
    item++;
    iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 0);
    iMenuSetOnOffItem(item + 1, D_8012DB4D, 0);
    for (i = 0, buttons = gButtonStrings; i < 9; i++) {
        int32_t map = D_8014FB68[i];
        /* Register hint: retail keeps the replaced string handle in s0 and the item offset in s1. */
        register int32_t handle __asm__("$16");
        if (map >= 0) {
            handle = TextReplaceString(D_8014F894[map + 5].text->string, *buttons);
            TextSetStringJustification(handle, 0);
            D_8014F894[map + 5].text->string = handle;
        }
        buttons++;
    }
}

/* SF3 unit: menu_i_flash_map_markers | iFlashMapMarkers */
/* SF3 retail BIN/MENU.OVL +0x6A70: iFlashMapMarkers (816 bytes); its .text is exactly the retail allocation. Written for SF3 from the retail disassembly (no SF1/SF2 source; SF2 MENU +0x68C0, 744 bytes, is the uncredited SF2 counterpart, shape 0.805). */
#include "sf2/recovered.h"

/* iFlashMapMarkers: map-screen marker flashing. A cosine of the system tick blends two colours (inline helper; the colours are passed by value and read byte-wise). With no current marker the player marker quad flashes; otherwise the player marker flashes and, unless the current marker is the special 0x1509C00 position or its objective check fails, the current marker quad flashes and is re-placed with InterfacePlaceQuad at the marker position packed in the map entry (x bits 8-17, y bits 18-25) with a 1-2-3-2 size cycle. The map markers are modelled as an array of 64-byte records (two 32-byte quads) after the player marker in the menu work area. */
#define MAP_X(b) ((int32_t)((b) << 14) >> 22)
#define MAP_Y(b) ((int32_t)((b) << 6) >> 24)

typedef struct MenuQuad { int32_t active; uint8_t d4[8]; uint32_t code; uint8_t d10[16]; } MenuQuad;
typedef struct MenuMarker { MenuQuad quad; MenuQuad pointer; } MenuMarker;
typedef struct MenuMapBlock {
    uint8_t unknown0[0x1DF8C];
    MenuMarker player;
    MenuMarker pq[11];
} MenuMapBlock;
typedef struct MenuMapList { int32_t count; uint32_t *items; int32_t hasCheck; int32_t (*check)(void); } MenuMapList;

extern int32_t rcos(int32_t a);

static inline uint32_t iMenuFlashColor(uint32_t bright, uint32_t dark)
{
    uint8_t out[4];
    int32_t t = (rcos(gSystemTick[0] << 8) + 4096) >> 5;
    int32_t i;

    out[3] = 0;
    for (i = 0; i < 3; i++)
        out[i] = (t * ((uint8_t *)&bright)[i] + (256 - t) * ((uint8_t *)&dark)[i]) >> 8;
    return *(uint32_t *)out;
}

void iFlashMapMarkers(void)
{
    extern MenuMapBlock *MenuGlobal_80117688;
    extern int32_t mCurItem;
    extern int16_t gSysInfo;
    extern MenuMapList menuLevelInfo_80146AF8[];
    extern void InterfacePlaceQuad(MenuQuad *quad, int32_t a, uint32_t pos, int32_t b, int32_t c);
    MenuQuad *player = &MenuGlobal_80117688->player.quad;
    MenuMapList *map;
    uint32_t *entry;
    uint32_t bits;
    MenuMarker *marker;
    int32_t n;
    uint32_t color;
    uint32_t pos;

    if (mCurItem >= 0) {
        map = &menuLevelInfo_80146AF8[gSysInfo];
        entry = &map->items[mCurItem];
        color = iMenuFlashColor(0xA4A45C, 0xC05C00);
        bits = *entry;
        player->code = color | 0x28000000;
        if ((bits & 0x3FFFF00) == 0x1509C00)
            return;
        if ((bits & 0xF0) && map->hasCheck && ((bits >> 4) & 0xF) != map->check())
            return;
        marker = MenuGlobal_80117688->pq + mCurItem;
        marker->quad.code = iMenuFlashColor(0x5C5CFF, 0xFFFF) | 0x28000000;
        if (marker->quad.active == 0)
            return;
        n = (gSystemTick[0] >> 1) & 3;
        pos = (MAP_X(*entry) & 0xFFFF) | (MAP_Y(*entry) << 16);
        if (n > 1)
            n = 5 - n;
        else
            n = n + 1;
        InterfacePlaceQuad(&marker->quad, 0, pos, n, n);
    } else
        player->code = iMenuFlashColor(0x5CFFFF, 0x5CFF) | 0x28000000;
}

/* SF3 unit: menu_i_menu_move_cursor | MenuFunction_06DA0 iMenuMoveCursor */
/* SF3 retail BIN/MENU.OVL +0x6DA0 (MenuFunction_06DA0, 92 bytes) and +0x6DFC (iMenuMoveCursor, 772 bytes):
 * one 864-byte .text, exactly the retail allocation 0x6DA0-0x7100. */
#include "sf2/recovered.h"

/* MenuFunction_06DA0: MENU counterpart of MENU2 MenuFunction_06990 (src/recovered/menu2_function_06990.c):
 * reads the second byte of the menu-table pair for the current index, runs the two clean-up callees
 * and passes the byte on with (1, 1). */
void MenuFunction_06DA0(void)
{
    typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
    extern uint8_t menuIndex_8014F980;
    extern MenuPair menuTable_8014FE08[];
    extern void MenuCallee_8014EBEC(void);
    extern void MenuCallee_8002D364(void);
    extern void MenuCallee_8002ACBC(int32_t value, int32_t a, int32_t b);
    int32_t value = menuTable_8014FE08[menuIndex_8014F980 - 1].second;
    MenuCallee_8014EBEC();
    MenuCallee_8002D364();
    MenuCallee_8002ACBC(value, 1, 1);
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuMoveCursor, SF2 637040a). Cursor POLY_G4 xy words at MenuGlobal+0x6C20.. (SF2 +0x5F48..). Renamed SF2-address labels: D_8014B1C0->D_8014FC50, D_8014B1C8->D_8014FC58, MenuGlobal_80114920->MenuGlobal_80117688. */
/* iMenuMoveCursor: Eases the four menu selection-cursor rectangle components (x, y, w, h in 10.6 fixed point at D_8014FC50) toward mSelectionRect: while the distance exceeds half the per-component step it adds the step, otherwise it snaps to the target and clears the step. Then writes the rectangle as the four xy words of the cursor POLY_G4 at MenuGlobal_80117688+0x5F40. */
void iMenuMoveCursor(void)
{
    #define ABS(x) ((x) < 0 ? -(x) : (x))
    #define MOVE_CURSOR(i)                                          \
        if (ABS(D_8014FC58[i] / 2) < ABS(mSelectionRect[i] - D_8014FC50[i])) \
            D_8014FC50[i] += D_8014FC58[i];                                       \
        else {                                                      \
            D_8014FC58[i] = 0;                                             \
            D_8014FC50[i] = mSelectionRect[i];                             \
        }
    extern int16_t mSelectionRect[];
    extern int16_t D_8014FC50[];
    extern int16_t D_8014FC58[];
    extern uint8_t *MenuGlobal_80117688;
    int32_t half;
    int32_t x, y, x2, y2;
    uint8_t *base;

    MOVE_CURSOR(0)
    MOVE_CURSOR(1)
    MOVE_CURSOR(2)
    MOVE_CURSOR(3)
    x = D_8014FC50[0] >> 6;
    y = D_8014FC50[1] >> 6;
    x2 = x + (D_8014FC50[2] >> 6);
    y2 = y + (D_8014FC50[3] >> 6);
    base = MenuGlobal_80117688;
    *(uint32_t *)(base + 0x6c20) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c30) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c28) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + 0x6c38) = (x2 & 0xffff) | (y2 << 16);
}

/* SF3 unit: menu_i_menu_text_finally_here | iMenuAllocate iMenuJoystickHandle iMenuStart iMenuTextFinallyHere */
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

void iMenuAllocate(void)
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

/* SF3 unit: menu_i_menu_stop | iMenuStop */
/* SF3 retail BIN/MENU.OVL +0x829C: iMenuStop (1,092 bytes). Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). (Grouping with iCreateMultiString and iMenuGenericStart would be whole-allocation exact, 2,352 bytes, but iMenuGenericStart carries the jump-table .rdata and the gate allows rdata_address only on the first function of a source.) */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0805C). iMenuStop: MENU overlay shutdown (leave handlers, poly/window cleanup, VRAM page restore, back to interface mode 1). SF3 poly ranges +0xCD8, fade block +0xD58, extra VRAM page 0x1D. Renamed labels: D_8011F1E0->D_80121F14, D_80136B4C->D_8013A6E0, D_80142188->D_80146988, D_801423FC->D_80146C34, D_8014AC48->D_8014F6C8, D_8014AEEC->D_8014F974, MenuCallee_801434C8->iMenuPopMenu, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014AC30->MenuGlobal_8014F6B0, MenuGlobal_8014AC34->MenuGlobal_8014F6B4, MenuGlobal_8014AC38->MenuGlobal_8014F6B8, MenuGlobal_8014AC3C->MenuGlobal_8014F6BC, MenuGlobal_8014AEE4->MenuGlobal_8014F96C, MenuGlobal_8014B1B4->MenuGlobal_8014FC44. */
/* iMenuStop: MENU overlay shutdown: forces the interface off, plays the exit cue, removes the pending query string, runs the current mode's leave handler (or the highlighted item's when on the top menu) once the change delay has elapsed, deletes every menu poly from the text camera, removes the four text windows, frees the packet area, pops the system state, restores the saved background, restreams any VRAM pages the menu evicted, and returns the interface to mode 1. */
void iMenuStop(void) {
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t MenuGlobal_8014FC44[];
    extern char D_80146C34[];
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014F974[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t MenuGlobal_8014F6B4;
    extern int32_t MenuGlobal_8014F6B8;
    extern int32_t MenuGlobal_8014F6BC;
    extern int32_t MenuGlobal_8014F96C;
    extern int32_t D_8014F6C8;
    extern int16_t D_80121F14;
    extern uint8_t D_8013A6E0[];
    extern uint16_t MenuGlobal_80123666;
    extern uint8_t D_80146988[];
    extern void iMenuPopMenu(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextActivateAllWindows(int32_t on);
    extern void SysStatePop(void);
    extern void LoadImage(void *rect, void *src);
    extern void StreamVramPage(int32_t page, int32_t bank);
    uint8_t *base;
    uint8_t *p;
    uint8_t *cam;
    int32_t i;
    int32_t mode;
    struct SF2MenuMode32 *modes;

    base = MenuGlobal_80117688[0];
    InterfaceForceOff(0, 1);
    SysPlaySong(5, 2, 0, 0);
    if (MenuGlobal_8014FC44[0] != -1) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014FC44[0], D_80146C34));
        MenuGlobal_8014FC44[0] = -1;
    }
    if (gSystemTick[0] >= mMenuChangeTime) {
        mode = mMenuMode;
        if (mode == 5) {
            iMenuPopMenu();
            mode = mMenuMode;
        }
        modes = mMenuModes;
        if (modes[mode].leave != 0)
            modes[mode].leave(0xE);
        else if (mode == 0 && modes[D_8014F974[mCurItem]].leave != 0)
            modes[D_8014F974[mCurItem]].leave(0xE);
    }
    cam = (uint8_t *)gTextCamera;
    MenuGlobal_80117688[0] = 0;
    for (p = base + 0x59B0; p < base + 0x5F50; p += 0x30)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x5F50; p < base + 0x64F0; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x64F0; p < base + 0x6820; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x6820; p < base + 0x69D0; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x69D0; p < base + 0x6C10; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    EGSDisplayDeletePoly(cam, base + 0x6C10);
    for (p = base + 0x1E290; p < base + 0x1E2B0; p += 0x20)
        EGSDisplayDeletePoly(cam, p);
    TextRemoveWindowNow(MenuGlobal_8014F6B0);
    TextRemoveWindowNow(MenuGlobal_8014F6B4);
    TextRemoveWindowNow(MenuGlobal_8014F6B8);
    TextRemoveWindowNow(MenuGlobal_8014F6BC);
    MenuGlobal_8014F96C = -1;
    mMenuChangeTime = -1;
    TextActivateAllWindows(1);
    EGSDisplayPacketAreaFree();
    SysStatePop();
    DrawSync(0);
    LoadImage(D_80146988, base + 0x1E2B0);
    if (D_8014F6C8 & 0x80) {
        for (i = 0; i < 3; i++) {
            if (D_8013A6E0[i])
                StreamVramPage(i, 0);
            else if (D_8013A6E0[i + 6])
                StreamVramPage(i + 6, 0);
            else if (D_80121F14 >= 2) {
                if (D_8013A6E0[i + 0x20])
                    StreamVramPage(i, 1);
                else if (D_8013A6E0[i + 0x26])
                    StreamVramPage(i + 6, 1);
            }
        }
    }
    if (D_8014F6C8 & 0x40) {
        StreamVramPage(0xE, 0);
        StreamVramPage(0xF, 0);
        StreamVramPage(0x1D, 0);
        StreamVramPage(0x1E, 0);
    }
    MenuGlobal_80123666 = (MenuGlobal_80123666 | 1) & ~0x80;
    InterfaceSetMode(0, 1);
}

/* SF3 unit: menu_i_create_multi_string | iCreateMultiString */
/* SF3 retail BIN/MENU.OVL +0x86E0: iCreateMultiString. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round108.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char MenuFormat_80146D98[];
    extern int32_t MenuCallee_800F3170(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += MenuCallee_800F3170(buffer, MenuFormat_80146D98, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
    }
}

/* SF3 unit: menu_i_menu_generic_start | iMenuGenericStart */
/* SF3 retail BIN/MENU.OVL +0x8778: iMenuGenericStart. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0852C, SF2 637040a). Menu font at MenuGlobal+16000 (SF2 +13672); its 8-entry jump table is checked at 0x80146DA8. Renamed SF2-address labels: D_80142580->D_80146DA0, D_8014AEEC->D_8014F974, D_8014B4D8->D_8014FF60, D_8014B578->D_80150004, D_8014B580->D_8015000C, D_8014B5A8->D_80150034, D_8014B5C4->D_80150050, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC30->MenuGlobal_8014F6B0, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iMenuGenericStart: MENU overlay mode text builder: clears the menu string-ticket pool, picks the current mode (or the mode mapped from the current item), runs its init hook when restarting, skips used font slots for mode 10, then for each entry from the start index builds one to three strings by entry type (plain, dashed, on/off or slider pairs via iCreateMultiString, fixed labels), adds them to the menu text window, records their tickets and advances the font cursor; it truncates the mode on a full window and finally runs the mode's done and enter hooks. */
void iMenuGenericStart(int32_t start)
{
    extern void iCreateMultiString(int32_t count, char *buffer, char **locations, ...);
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014F974[];
    extern int32_t MenuSource_8014FBB8[];
    extern char *D_8014FF60[4];
    extern char *D_80150004[2];
    extern char D_80146DA0[];
    extern char *D_80150050;
    extern char *D_8015000C;
    extern char *D_80150034[3];
    extern struct SF2MenuEntry12 {
        int32_t type;
        char **text;
        int32_t *strings;
    } mGenericMenuEntries[];
    extern struct SF2MenuMode32 {
        int32_t count;
        struct SF2MenuEntry12 *entries;
        uint8_t unknown_08[4];
        void (*init)(void);
        void (*done)(void);
        void (*leave)(int32_t mode);
        void (*enter)(int32_t item);
        void (*update)(void);
    } mMenuModes[];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[6];
    struct SF2Font16 *font = (struct SF2Font16 *)(MenuGlobal_80117688 + 0x3E80);
    int32_t mode = mMenuMode;
    struct SF2MenuMode32 *m;
    struct SF2MenuEntry12 *entry;
    int32_t *cursor;
    int32_t window;
    int32_t i;
    int32_t n;
    if (MenuGlobal_8014F6B0 == -1)
        return;
    for (i = 34; i >= 0; i--)
        MenuSource_8014FBB8[i] = -1;
    {
        int32_t index;
        if (mode == 0)
            index = D_8014F974[mCurItem];
        else
            index = mode;
        m = &mMenuModes[index];
    }
    if (start < 0) {
        if (m->init != 0)
            m->init();
        start = 0;
    }
    window = MenuGlobal_8014F6B0;
    if (mode == 10 || (mode == 0 && D_8014F974[mCurItem] == 10)) {
        while ((font++)->word[0] != 0)
            ;
        font--;
    }
    entry = &m->entries[start];
    if (entry != 0) {
        cursor = MenuSource_8014FBB8;
        for (i = start; i < m->count; i++, entry++) {
            if (m->entries == mGenericMenuEntries && entry >= m->entries + 16)
                break;
            strs[0] = *entry->text;
            n = 0;
            switch (entry->type) {
            case 0:
                if (entry->text != 0)
                    n = 1;
                break;
            case 1:
                strs[0] = D_80146DA0;
                n = 2;
                strs[1] = *entry->text;
                break;
            case 2:
                if (entry->text != 0) {
                    n = 3;
                    iCreateMultiString(2, buffer, &strs[1], D_8014FF60[3], D_8014FF60[2]);
                } else {
                    n = 2;
                    iCreateMultiString(2, buffer, &strs[0], D_8014FF60[3], D_8014FF60[2]);
                }
                break;
            case 3:
                if (entry->text != 0) {
                    n = 3;
                    iCreateMultiString(2, buffer, &strs[1], D_8014FF60[1], D_8014FF60[0]);
                } else {
                    n = 2;
                    iCreateMultiString(2, buffer, &strs[0], D_8014FF60[1], D_8014FF60[0]);
                }
                break;
            case 4:
                iCreateMultiString(2, buffer, &strs[1], D_80150004[1], D_80150004[0]);
                n = 3;
                break;
            case 5:
                n = 2;
                strs[1] = D_80150050;
                break;
            case 6:
                n = 2;
                strs[1] = D_8015000C;
                break;
            case 7:
                n = 3;
                strs[0] = D_80150034[0];
                strs[1] = D_80150034[1];
                strs[2] = D_80150034[2];
                break;
            }
            if (n != 0) {
                entry->strings = cursor;
                cursor += n;
                if (n == 1)
                    *entry->strings = TextAddString(window, strs[0], -1, font);
                else
                    TextAddStringMulti(window, n, strs, -1, font, entry->strings);
                if (*entry->strings == -1) {
                    m->count = i;
                    return;
                }
                TextStringMakeNoise(*entry->strings, 1);
                font += TextStringLength(*entry->strings, 1);
            } else {
                entry->strings = 0;
            }
        }
    }
    if (m->done != 0)
        m->done();
    if (mode != 0 && m->enter != 0)
        m->enter(mCurItem);
}

/* SF3 unit: menu_menu_execute | MenuExecute */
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
    extern int16_t D_8014F6CC, D_8014F6CE, D_8014F6D0;
    uint8_t *fade;

    if (menuTime_801223B8 < menuNextUpdate_8014F96C) {
        iMenuStart();
        D_8014F6CC = SysSoundGetMasterVolume(0);
        D_8014F6CE = SysSoundGetMasterVolume(1);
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
        fade = (uint8_t *)(uintptr_t)(menuBase_80117688 + 0x1E6B0);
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


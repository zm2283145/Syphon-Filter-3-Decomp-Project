/* SF3 unit: menu2_i_get_shown_objectives | iGetShownObjectives */
/* SF3 retail BIN/MENU2.OVL +0x478; identical body to MENU +0x4C0.
 * Counterpart name from the SF2 SYPHON.MAP: iGetShownObjectives (40 bytes)
 * follows iMenuVolumeMusicStop (72 bytes) there, the same pair as MENU2
 * +0x430 / +0x478. Returns the objective bits that are shown but neither
 * completed nor failed. Word names are authored guesses. */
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

/* SF3 unit: menu2_function_00504 | MenuFunction_00504 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iTokyoMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 37 - 24;
    int32_t y = input[2] / -37 - 104;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu2_function_00568 | MenuFunction_00568 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iTokyoWhichMap(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[1] >= -1439)
        return 3;
    if ((int32_t)values.word[0] < -1300 || (int32_t)values.word[1] < -2300)
        return 1;
    return 2;
}

/* SF3 unit: menu2_function_0070c | MenuFunction_0070C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iAfrica2WhichMap(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[0] > 6000 && (int32_t)values.word[1] < 1600) {
        return 2;
    }
    return 1;
}
/* SF3 unit: menu2_function_007dc | MenuFunction_007DC */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iAfghan2WhichMap(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[1] < -3100) {
        return 2;
    }
    return 1;
}

/* SF3 unit: menu2_transform_0834 | MenuTransform_0834 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iLondon1MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t low = input[2] / 54 - 51;
    int32_t high = input[0] / 56 + 21;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}
/* SF3 unit: menu2_function_00898 | MenuFunction_00898 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iLondon1WhichMap(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    int32_t y = values.word[1];
    if (y < -150)
        return 1;
    if (y < 530)
        return 2;
    if (y < 1100)
        return 3;
    return 4;
}

/* SF3 unit: menu2_transform_0a2c | MenuTransform_0A2C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iAfghan3MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / -88 - 38;
    int32_t y = input[2] / 98 - 84;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu2_transform_0a8c | MenuTransform_0A8C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iTriage1MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t low = input[2] / 94 - 163;
    int32_t high = input[0] / 94 - 4;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}

/* SF3 unit: menu2_transform_0af0 | MenuTransform_0AF0 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iTriage2MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t low;
    int32_t high;
    if (input[2] > -5000) {
        low = input[2] / 31 - 69;
        high = input[0] / 35 - 5;
    } else {
        low = input[2] / 64 + 328;
        high = input[0] / 68 - 2;
    }
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}

/* SF3 unit: menu2_function_00ba4 | MenuFunction_00BA4 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iTriage2WhichMap(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[2] > -5000) {
        return 2;
    }
    return 1;
}

/* SF3 unit: menu2_function_00cc0 | MenuFunction_00CC0 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iRidgeWhichMap(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[1] < -300 && (int32_t)values.word[0] > -1000) {
        return 2;
    }
    return 1;
}

/* SF3 unit: menu2_transform_0d2c | MenuTransform_0D2C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iSenateMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t low;
    int32_t high;
    if (input[1] > -400) {
        low = input[0] / 42 - 70;
        high = input[2] / -42 + 23;
    } else {
        low = input[0] / 59 - 177;
        high = input[2] / -58 + 38;
    }
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}

/* SF3 unit: menu2_map_section_0df0 | Menu2MapSection_0DF0 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;
extern int32_t menu2CurrentMapSection(void);

int32_t iSenateWhichMap(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -400) {
        return 3;
    }
    return menu2CurrentMapSection();
}

/* SF3 unit: menu2_select_current | iMenuSelectCurrent */
#include "sf3/recovered.h"

extern int32_t menuSelection_8014F1E8;
extern void MenuCallee_80148DBC(int32_t selection);

void iMenuSelectCurrent(void)
{
    MenuCallee_80148DBC(menuSelection_8014F1E8);
}

/* SF3 unit: menu2_i_draw_instructions | iDrawInstructions */
/* SF3 retail BIN/MENU2.OVL +0xE7C: iDrawInstructions. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). Same C as MENU iDrawInstructions (src/recovered/menu_menu_map_section_0e38.c) with the MENU2 data addresses. */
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
    extern int32_t MenuGlobal_8014F1E0;
    extern int32_t MenuGlobal_8014F654[];
    extern int32_t MenuGlobal_8014F658;
    extern char *MenuInstructionText_8014FB48[];
    int32_t *shown = MenuGlobal_8014F654;
    char buffer[40];
    char *text;
    int32_t font;
    int32_t string;
    TextRect *rect;

    if (*shown != first || MenuGlobal_8014F658 != second) {
        *shown = first;
        MenuGlobal_8014F658 = second;
        if (MenuGlobal_8014F1E0 != -1) {
            register int32_t none __asm__("$3") = 10;
            if (first == none) {
                TextRemoveWindow(MenuGlobal_8014F1E0);
            } else {
                TextRemoveWindowNow(MenuGlobal_8014F1E0);
            }
        }
        if (first != 10) {
            text = MenuInstructionText_8014FB48[first];
            if (second != 10) {
                sprintf(buffer, MenuInstructionFormat_80146C28, text, MenuInstructionText_8014FB48[second]);
            } else {
                strcpy(buffer, text);
            }
            font = MenuGlobal_80117688 + 0x5820;
            TextSetWindowJustification(MenuGlobal_8014F1E0, 0);
            TextSetWindowColor(MenuGlobal_8014F1E0, 0x82, 0xA0, 0xC8);
            string = TextAddString(MenuGlobal_8014F1E0, buffer, -1, font);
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

/* SF3 unit: menu2_set_selection | iSetSelection */
#include "sf3/recovered.h"

// SYM mCursorTarget=0x8014F738
// SYM mCursorCurrent=0x8014F740
// SYM mCursorStep=0x8014F748
typedef struct MenuCursorRect { int16_t v[4]; } MenuCursorRect;
extern MenuCursorRect mCursorTarget[];
extern MenuCursorRect mCursorCurrent;
extern MenuCursorRect mCursorStep;

void iSetSelection(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    int32_t d0, d1, d2, d3;

    *(uint32_t *)&mCursorTarget[0].v[0] = ((left << 6) & 0xFFFF) | (top << 22);
    d0 = mCursorTarget[0].v[0] - mCursorCurrent.v[0];
    d1 = mCursorTarget[0].v[1] - mCursorCurrent.v[1];
    *(uint32_t *)&mCursorTarget[0].v[2] = ((right << 6) & 0xFFFF) | (bottom << 22);
    d2 = mCursorTarget[0].v[2] - mCursorCurrent.v[2];
    d3 = mCursorTarget[0].v[3] - mCursorCurrent.v[3];
    mCursorStep.v[0] = d0 / 4;
    mCursorStep.v[1] = d1 / 4;
    mCursorStep.v[2] = d2 / 4;
    mCursorStep.v[3] = d3 / 4;
}
/* SF3 unit: menu2_i_menu_set_menu | iMenuSetMenu */
/* iMenuSetMenu: ported from SF2 src/recovered/overlay_sweep_round10.c (SF2 MENU 0x801430DC, 744 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 MENU2 +0x11C8 twin; SF3 selects interface mode 8 (SF2 7) and
 * writes the menu fade byte at +0x1E6B0 (SF2 +0x1D958); same body as MENU +0x11E8. */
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

/* SF3 unit: menu2_function_014b0 | MenuFunction_014B0 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM menuWord_8014F478=0x8014F478
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_80147B18=0x80147B18
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern uint8_t menuIndex_8014F47C;
extern MenuPair menuTable_8014F8F8[];
extern int32_t menuWord_8014F478;
extern int32_t menuSelection_8014F1E8;
extern void MenuCallee_80147B18(int32_t value);

void iMenuPushMenu(int32_t value)
{
    int32_t i;

    while (menuIndex_8014F47C >= 10) {
        for (i = 0; i < 10; i++) {
            menuTable_8014F8F8[i].first = menuTable_8014F8F8[i + 1].first;
            menuTable_8014F8F8[i].second = menuTable_8014F8F8[i + 1].second;
        }
        menuIndex_8014F47C--;
    }
    menuTable_8014F8F8[menuIndex_8014F47C].first = menuWord_8014F478;
    menuTable_8014F8F8[menuIndex_8014F47C].second = menuSelection_8014F1E8;
    menuIndex_8014F47C++;
    MenuCallee_80147B18(value);
}

/* SF3 unit: menu2_i_menu_pop_menu | iMenuPopMenu */
/* SF3 retail BIN/MENU2.OVL +0x15B4. Counterpart name from the SF2 SYPHON.MAP
 * (iMenuPopMenu follows iMenuPushMenu there with the same 160-byte extent);
 * same body as MENU +0x15D4. Inverse of the MENU2 push at +0x14B0. */
#include "sf3/recovered.h"

void iMenuPopMenu(void)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SfMenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct SfMenuMode32 {
        int32_t count;
        uint8_t unknown_04[20];
        void (*select)(int32_t item);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void MenuCallee_80146D80(void);
    extern void iMenuSetMenu(int32_t mode);
    MenuCallee_80146D80();
    if (mPrevMenuDepth != 0) {
        mPrevMenuDepth--;
        iMenuSetMenu(mPrevMenuModes[mPrevMenuDepth].mode);
        mCurItem = mPrevMenuModes[mPrevMenuDepth].item;
        if (mMenuMode == 0) {
            mMenuModes[0].select(mCurItem);
        }
    }
}

/* SF3 unit: menu2_function_01418 | MenuFunction_01418 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

void iMenuAbortGame(int32_t enabled)
{
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_800609A8(int32_t first, int32_t second);
    extern void MenuCallee_8002BDC0(int32_t option);
    extern uint8_t MenuGlobal_80120906;
    extern uint8_t MenuGlobal_8011F624;
    if (enabled) {
        MenuCallee_8002BDC0(5);
        MenuCallee_8014A1AC();
        MenuCallee_8008DF60();
        MenuCallee_800609A8(0, 0);
        *(uint16_t *)&MenuGlobal_80120906 &= ~1;
    } else if (MenuGlobal_8011F624) {
        MenuCallee_8014A1AC();
    }
}
/* SF3 unit: menu2_i_menu_query_direct | iMenuQueryDirect */
/* SF3 retail BIN/MENU2.OVL +0x172C: iMenuQueryDirect. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuQueryDirect, SF2 637040a).  Renamed SF2-address labels: D_8014AEC0->D_8014F444, D_8014AED0->D_8014F454, D_8014AED4->D_8014F458, D_8014AF9C->D_8014F520, MenuGlobal_8014AEDC->MenuGlobal_8014F460, MenuGlobal_8014AEE0->MenuGlobal_8014F464. */
/* iMenuQueryDirect: Opens a menu query: records the query type, switches to (or pushes) menu mode 5, stores the callback, query text and initial item, then by type draws the instruction line and sets the query answer state. */
void iMenuQueryDirect(int32_t text, int32_t type, int32_t item, void (*callback)(void))
{
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern int32_t MenuGlobal_8014F460;
    extern void (*MenuGlobal_8014F464)(void);
    extern int32_t D_8014F444;
    extern int32_t D_8014F454;
    extern int32_t D_8014F458;
    extern int32_t D_8014F520;
    extern void iMenuSetMenu(int32_t mode);
    extern void iMenuPushMenu(int32_t mode);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t *state = &D_8014F520;
    MenuGlobal_8014F460 = type;
    if (mMenuMode == 5)
        iMenuSetMenu(5);
    else
        iMenuPushMenu(5);
    MenuGlobal_8014F464 = callback;
    D_8014F444 = text;
    mCurItem = item;
    switch ((uint32_t)type) {
    case 0:
        iDrawInstructions(8, 10);
    case 1:
        *state = 1;
        D_8014F454 = 0;
        D_8014F458 = 0;
        break;
    case 2:
        iDrawInstructions(0, 4);
        *state = 2;
        D_8014F454 = 2;
        D_8014F458 = 0;
        break;
    }
}

/* SF3 unit: menu2_function_01860 | MenuFunction_01860 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM TitleCallee_800AAC44=0x800AAC44
// SYM MenuCallee_800AA2B4=0x800AA2B4
// SYM MenuCallee_80147A78=0x80147A78
typedef struct MenuYesNo { int32_t unknown0; int32_t unknown4; SfAddress *sprites; } MenuYesNo;
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern int32_t MenuCallee_800AA2B4(SfAddress sprite, int32_t a);
extern void MenuCallee_80147A78(int32_t value);

void iMenuSetOnOffItem(MenuYesNo *query, int32_t yes, int32_t active)
{
    if (active) {
        if (yes) {
            TitleCallee_800AAC44(query->sprites[1], 160, 90, 90);
            TitleCallee_800AAC44(query->sprites[2], 140, 240, 140);
            MenuCallee_80147A78(MenuCallee_800AA2B4(query->sprites[2], 0));
        } else {
            TitleCallee_800AAC44(query->sprites[1], 240, 140, 140);
            TitleCallee_800AAC44(query->sprites[2], 90, 160, 90);
            MenuCallee_80147A78(MenuCallee_800AA2B4(query->sprites[1], 0));
        }
    } else {
        if (yes) {
            TitleCallee_800AAC44(query->sprites[1], 100, 60, 60);
            TitleCallee_800AAC44(query->sprites[2], 90, 160, 90);
        } else {
            TitleCallee_800AAC44(query->sprites[1], 160, 90, 90);
            TitleCallee_800AAC44(query->sprites[2], 60, 100, 60);
        }
    }
}

/* SF3 unit: menu2_function_0198c | MenuFunction_0198C */
#include "sf3/menu2_names.h"
#include <stdint.h>

/* SF3 retail BIN/MENU2.OVL +0x198C (416 bytes): iMenuBuildSlider. MENU2 twin of MENU
 * MenuFunction_019EC (menu slider box builder). SF1 counterpart: MenuBuildSliderBox. */
void iMenuBuildSlider(void *object, int32_t y, int32_t width, int32_t value)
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

/* SF3 unit: menu2_function_01ce4 | MenuFunction_01CE4 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM menuText_8014F388=0x8014F388
// SYM menuYes_8014FBA0=0x8014FBA0
// SYM MenuCallee_80147E00=0x80147E00
// SYM menuState_8012D79C=0x8012D79C
// SYM MenuCallee_80065494=0x80065494
// SYM menuModes_8014F470=0x8014F470
// SYM menuValues_80122318=0x80122318
// SYM SysPlaySong=0x8008FA58
extern int32_t menuSelection_8014F1E8;
extern void *menuText_8014F388;
extern int32_t menuYes_8014FBA0;
extern void MenuCallee_80147E00(int32_t mode);
extern SfAddress menuState_8012D79C;
extern int32_t MenuCallee_80065494(SfAddress state);
extern uint8_t menuModes_8014F470[];
extern int32_t *menuValues_80122318;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);

void iExecuteMain(void)
{
    switch (menuSelection_8014F1E8) {
    case 0:
        if (menuText_8014F388 == &menuYes_8014FBA0) {
            MenuCallee_80147E00(7);
            return;
        }
        break;
    case 1:
    case 2:
        break;
    case 666:
        if (MenuCallee_80065494(menuState_8012D79C) <= 0)
            break;
    case 4:
        MenuCallee_80147E00(menuModes_8014F470[menuSelection_8014F1E8]);
        return;
    case 3:
        if (menuValues_80122318[3] >= 2) {
            MenuCallee_80147E00(menuModes_8014F470[menuSelection_8014F1E8]);
            return;
        }
        break;
    case 5:
        return;
    default:
        return;
    }
    SysPlaySong(5, 0, 0, 0);
}
/* SF3 unit: menu2_function_01e68 | MenuFunction_01E68 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_8014A110=0x8014A110
// SYM menuByte_80122388=0x80122388
// SYM MenuCallee_80148778=0x80148778
// SYM MenuCallee_80148180=0x80148180
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_8014A110(int32_t selection);
extern uint8_t menuByte_80122388;
extern void MenuCallee_80148778(void);
#ifdef SF_PS1_MATCHING
#define iMenuQuery MenuCallee_80148180
#endif
extern void iMenuQuery(int32_t a, int32_t b, int32_t c, int32_t d);

void iExecuteCheat(void)
{
    int32_t status = MenuCallee_8014A110(menuSelection_8014F1E8);
    if (status != 0 && status == 2) {
        if (!menuByte_80122388)
            MenuCallee_80148778();
        else
            iMenuQuery(119, 0, 0, 0);
    }
}

/* SF3 unit: menu2_function_01f0c | MenuFunction_01F0C */
#include "sf3/menu_peer_names.h"
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_80148180=0x80148180
// SYM MenuCallee_80147E00=0x80147E00
// SYM iMenuRestartLevel=0x80148020
// SYM iMenuAbortGame=0x80147FA4
extern int32_t menuSelection_8014F1E8;
#ifdef SF_PS1_MATCHING
#undef iMenuQuery
#define iMenuQuery MenuCallee_80148180
#endif
extern void iMenuQuery(int32_t a, int32_t b, int32_t c, void (*callback)(int32_t));
extern void MenuCallee_80147E00(int32_t value);
extern void iMenuRestartLevel(int32_t value);
extern void iMenuAbortGame(int32_t value);

void iExecuteOption(void)
{
    switch (menuSelection_8014F1E8) {
    case 0:
        iMenuQuery(77, 2, 0, iMenuRestartLevel);
        break;
    case 1:
        iMenuQuery(76, 2, 0, iMenuAbortGame);
        break;
    case 6:
        MenuCallee_80147E00(4);
        break;
    case 7:
        MenuCallee_80147E00(1);
        break;
    }
}

/* SF3 unit: menu2_i_weapon_change_allowed | iWeaponChangeAllowed */
#include "sf3/recovered.h"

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
            uint32_t mask = 1u << (bit & 31);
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

/* SF3 unit: menu2_function_02130 | MenuFunction_02130 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuState_8012D79C=0x8012D79C
// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM MenuCallee_80148904=0x80148904
// SYM menuBase_80117688=0x80117688
// SYM gTextCamera=0x80122720
// SYM EGSDisplayDeleteSprite=0x80012918
// SYM MenuCallee_8014E74C=0x8014E74C
// SYM MenuCallee_80148A20=0x80148A20
// SYM MenuCallee_8006606C=0x8006606C
// SYM MenuCallee_80148180=0x80148180
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern SfAddress menuState_8012D79C;
extern uint8_t menuIndex_8014F47C;
extern MenuPair menuTable_8014F8F8[];
extern uint8_t MenuCallee_80148904(void);
extern SfAddress menuBase_80117688;
extern void MenuCallee_8014E74C(void);
extern int32_t MenuCallee_80148A20(int32_t index);
extern void MenuCallee_8006606C(SfAddress state, int32_t value, int32_t c);
#ifdef SF_PS1_MATCHING
#define iMenuQuery MenuCallee_80148180
#endif
extern void iMenuQuery(int32_t a, int32_t b, int32_t c, int32_t d);

void iSelectWeapon(void)
{
    SfAddress state = menuState_8012D79C;
    int32_t index = menuTable_8014F8F8[menuIndex_8014F47C].second;

    if (MenuCallee_80148904()) {
        uint8_t *entry = (uint8_t *)(uintptr_t)menuBase_80117688 + (index * 44 + 0x1DCCC);
        if (*(SfAddress *)(entry + 40))
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, entry);
        MenuCallee_8014E74C();
        MenuCallee_8006606C(state, MenuCallee_80148A20(index), 0);
    } else {
        iMenuQuery(72, 0, 0, 0);
    }
}

/* SF3 unit: menu2_function_02210 | MenuFunction_02210 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_800A6998=0x800A6998
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_80148A20=0x80148A20
// SYM MenuCallee_8014807C=0x8014807C
// SYM iSelectWeapon=0x80148A80
// SYM MenuCallee_80148904=0x80148904
// SYM MenuCallee_801477CC=0x801477CC
extern SfAddress menuBase_80117688;
extern void MenuCallee_800A6998(void);
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_80148A20(int32_t selection);
extern void MenuCallee_8014807C(SfAddress entry, int32_t a, int32_t b, void (*callback)(void));
extern void iSelectWeapon(void);
extern uint8_t MenuCallee_80148904(void);
extern void MenuCallee_801477CC(int32_t a, int32_t b);

void iExecuteWeapon(void)
{
    SfAddress *list = (SfAddress *)(uintptr_t)(menuBase_80117688 + 15104);
    SfAddress *entry = list;
    int32_t i;

    for (i = 0; i < 40; i++, entry++) {
        if (!*entry)
            MenuCallee_800A6998();
    }
    MenuCallee_8014807C(list[MenuCallee_80148A20(menuSelection_8014F1E8)], 1, 0, iSelectWeapon);
    if (MenuCallee_80148904())
        MenuCallee_801477CC(3, 4);
    else
        MenuCallee_801477CC(4, 10);
}

/* SF3 unit: menu2_function_023a0 | iChangeGeneric iHandleOffScreen */
/* SF3 MENU2 +0x23A0: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_02214) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014AF00->D_8014F484, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuGlobal_8014AC3C->MenuGlobal_8014F1E4, func_8014A67C->func_8014EC28. */
#include "sf2/recovered.h"

/* iHandleOffScreen: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void iHandleOffScreen(int32_t n)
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
 * iHandleOffScreen 204 and iChangeGeneric 436 bytes, the same extents as iHandleOffScreen (+0x23A0) and this
 * routine. Own reconstruction of the re-split tail of the old merged range; grouped in this source
 * so the emitted .text (204 + 436 = 640 bytes) is exactly the retail allocation.
 * Generic menu item change: dims the current item, wraps the new index, plays the move sound and
 * highlights the new item (or hands an off-screen item to iHandleOffScreen (+0x23A0)). */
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

/* SF3 unit: menu2_i_change_main | iChangeMain */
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
    poly = (struct Poly *)(MenuGlobal_80117688 + 0x69d0) + mCurItem * 4;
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
    poly = (struct Poly *)(MenuGlobal_80117688 + 0x69d0) + mCurItem * 4;
    for (i = 3; i >= 0; i--)
        poly[i].rgbc = color;
    SysPlaySong(5, 2, 0, 0);
    iSetSelection(0x41, (mCurItem << 4) | 10, 0x5a, 0xb);
}

/* SF3 unit: menu2_i_change_briefing | iChangeBriefing */
#include "sf3/recovered.h"

extern uint32_t gSystemTick[];

void iChangeBriefing(int32_t item)
{
    extern int32_t *gBriefings;
    extern uint32_t mMenuChangeTime;
    extern int32_t mCurItem;
    extern struct SfMenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } mGenericMenuEntries[];
    extern struct SfMenuMode32 {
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
        struct SfMenuMode32 *mode;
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

/* SF3 unit: menu2_function_02a34 | MenuFunction_02A34 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuCount_8014F460=0x8014F460
// SYM MenuCallee_80147988=0x80147988
// SYM SysPlaySong=0x8008FA58
// SYM menuSprites_8014F45C=0x8014F45C
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM MenuCallee_800AA2B4=0x800AA2B4
// SYM MenuCallee_80147A78=0x80147A78
extern uint32_t menuCount_8014F460;
extern void MenuCallee_80147988(int32_t a, int32_t b, int32_t c, int32_t d);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern SfAddress *menuSprites_8014F45C;
extern int32_t menuSelection_8014F1E8;
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern int32_t MenuCallee_800AA2B4(SfAddress sprite, int32_t a);
extern void MenuCallee_80147A78(int32_t value);

void iChangeQuery(int32_t item)
{
    SfAddress *sprites;

    if (menuCount_8014F460 < 2) {
        MenuCallee_80147988(0, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 2, 0, 0);
    sprites = menuSprites_8014F45C;
    if (item >= 2)
        item = 0;
    else if (item < 0)
        item = 1;
    TitleCallee_800AAC44(sprites[menuSelection_8014F1E8], 110, 130, 200);
    menuSelection_8014F1E8 = item;
    TitleCallee_800AAC44(sprites[item], 180, 180, 240);
    MenuCallee_80147A78(MenuCallee_800AA2B4(sprites[menuSelection_8014F1E8], 0));
}

/* SF3 unit: menu2_i_change_map | iChangeMap */
#include <stdint.h>

/* SF3 retail BIN/MENU2.OVL +0x2B38 (1740 bytes): iChangeMap. MENU2 twin of MENU iChangeMap (same C, MENU2
 * data and callee addresses). Ported from SF2 iChangeMap. */
#define MAP_X(b) ((int32_t)((b) << 14) >> 22)
#define MAP_Y(b) ((int32_t)((b) << 6) >> 24)

void iChangeMap(int32_t item)
{
    struct MapList { int32_t count; uint32_t *items; int32_t check; int32_t (*current)(void); };
    extern int32_t MenuGlobal_8014F1EC;
    extern int16_t gSysInfo;
    extern const struct MapList menuLevelInfo_80146AF8[];
    extern int32_t mCurItem;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F1D8;
    extern uint8_t *gObjectives;
    extern char D_80146C38[];
    extern char *D_8014FBA8;
    extern char *D_8014FBAC;
    extern char *D_8014FBB0;
    extern uint32_t D_8014F380;
    extern int32_t MenuSource_8014F6A8;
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

    if (!(MenuGlobal_8014F1EC & 0x80)) {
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
    TextRemoveWindowNow(MenuGlobal_8014F1D8);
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
            string = TextAddString(MenuGlobal_8014F1D8, *(char **)(gObjectives + (*entry & 0xf) * 4 + 0xa4), -1, font);
        else {
            name = *(char **)(gObjectives + (*entry & 0xf) * 4 + 0xa4);
            if ((*entry & 0x3ffff00) != 0x1509c00)
                prefix = D_8014FBB0;
            else
                prefix = D_8014FBAC;
            if (strlen(name) + strlen(prefix) + 3 >= 80)
                strlen(prefix);
            sprintf(buf, D_80146C38, prefix, name);
            string = TextAddString(MenuGlobal_8014F1D8, buf, -1, font);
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
        entry = &D_8014F380;
        string = TextAddString(MenuGlobal_8014F1D8, D_8014FBA8, -1, font);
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
    MenuSource_8014F6A8 = string;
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

/* SF3 unit: menu2_i_change_weapon | iChangeWeapon */
#include "sf3/menu_peer_names.h"
/* SF3 retail BIN/MENU2.OVL +0x320C: iChangeWeapon. Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iChangeWeapon, SF2 637040a). SF3 sprite records at MenuGlobal+0x1DCCC (SF2 +0x1CFF4), rounds-string font at +0x5760 (SF2 +0x4A58) and a 32-byte text buffer (SF2 24). Renamed SF2-address labels: D_801423FC->D_80146C34, D_8014B644->D_8014FBC4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014B1B4->MenuGlobal_8014F734. */
/* iChangeWeapon: Weapon-select change handler: hides the current item's sprite if shown, runs the generic change step and redraws instructions; unless the direction is 0x7F, re-adds the sprite for the newly selected weapon and either builds/updates the persistent rounds string (weapons whose gWeaponInfo byte +0xD is set) or clears and removes it. */
void iChangeWeapon(int32_t direction)
{
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t mCurItem;
    extern uint32_t gPlayerInfo;
    extern uint8_t gWeaponInfo[][36];
    extern int32_t MenuGlobal_8014F734[];
    extern char *D_8014FBC4;
    extern char D_80146C34[];
    extern void iChangeGeneric(int32_t direction);
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t iGetWeaponID(int32_t item);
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
    weapon = iGetWeaponID(mCurItem);
    EGSDisplayAddSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    if (gWeaponInfo[weapon][0xd] != 0) {
        int32_t *handle;
        font = *base + 0x5760;
        strcpy(text, D_8014FBC4);
        WeaponMakeRoundsString(player, weapon, text + 6);
        handle = MenuGlobal_8014F734;
        if (*handle != -1) {
            *handle = TextReplaceString(*handle, text);
        } else {
            *handle = TextAddPersistentString(text, font, 0x31, -0x54);
            TextSetStringIntensity(*handle, 110, 130, 200);
        }
    } else {
        int32_t *handle = MenuGlobal_8014F734;
        if (*handle != -1) {
            int32_t string = *handle;
            *handle = -1;
            TextRemoveString(TextReplaceString(string, D_80146C34));
        }
    }
}

/* SF3 unit: menu2_i_remove_maps | iRemoveMaps */
/* SF3 retail BIN/MENU2.OVL +0x3424: iRemoveMaps (444 bytes). The assembler pads its .text to 448 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iRemoveMaps: SF3 port of SF2 src/recovered/overlay_sweep_round6.c (sf_func_80145268, SF2 MENU +0x3118, 444 bytes): waits for streaming if the map is still loading, deletes the two map sprites, the player marker and frame polygons and the quads of the eleven map markers, resets the five main-menu string intensities, clears the target rectangle and restores the plasma palette. The map markers are modelled as an array of 64-byte records (two 32-byte quads) in the menu work area; SF3 moves the block by +0xCD8 and has 11 markers. Testing the marker through (base->pq + i)->active and deleting &base->pq[i] reproduces retail's two address forms without any computed byte offsets. */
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
    extern int32_t D_8014F758[];
    extern struct MenuBlk *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F1EC;
    extern uint8_t D_80146978[];
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iSetSelection(int32_t, int32_t, int32_t, int32_t);
    extern void PlasmaInitPalette(int32_t, void *);
    struct MenuBlk *base;
    SfAddress cam;
    int32_t i;
    uint32_t j;

    base = MenuGlobal_80117688;
    cam = gTextCamera;
    if (!(MenuGlobal_8014F1EC & 0x80)) {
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
    for (j = 0; j < 5; j++) {
        TextSetStringIntensity(D_8014F758[j], 0x6E, 0x82, 0xC8);
    }
    iSetSelection(0, 0, 0, 0);
    PlasmaInitPalette(4, D_80146978);
}

/* SF3 unit: menu2_i_leave_centering | iLeaveCentering */
/* SF3 retail BIN/MENU2.OVL +0x35E0: iLeaveCentering (288 bytes; the 288-byte .text is exactly the retail allocation). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iLeaveCentering, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). MENU2 has five centering strings (MENU: six). Renamed SF2-address labels: D_8014B1D8->D_8014F758, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666. */
/* iLeaveCentering: Leaves the screen-centering menu: deletes the centering poly from the text camera, resets the six centering strings' intensities (the last one highlighted), shifts POSITION by the change between the old and new screen offset, stores the new offset and clears bit 0 of MenuGlobal_80123666. */
void iLeaveCentering(void)
{
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t D_8014F758[];
    extern uint16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80123666;
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint32_t i;
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80117688 + 0x1E290);
    for (i = 0; i < 5; i++) {
        if (i == 4)
            TextSetStringIntensity(D_8014F758[i], 180, 180, 240);
        else
            TextSetStringIntensity(D_8014F758[i], 110, 130, 200);
    }
    POSITION[0] -= gScreenOffset[0] - mCurItem[0];
    POSITION[1] -= gScreenOffset[1] - mCurItem[1];
    gScreenOffset[0] = mCurItem[0];
    gScreenOffset[1] = mCurItem[1];
    MenuGlobal_80123666 &= 0xfffe;
}

/* SF3 unit: menu2_leave_weapon | iLeaveWeapon */
#include "sf3/recovered.h"

void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern SfAddress MenuGlobal_8011F9C4;
    extern void MenuCallee_800A40C0(void);
    extern void MenuCallee_8001285C(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014AC44 & 0x40)) {
        MenuCallee_800A40C0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + 0x1DCCC);
    first = MenuGlobal_8011F9C4;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_8001285C(first, entry);
        }
    }
}

/* SF3 unit: menu2_function_0379c | MenuFunction_0379C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

extern int8_t menuByte_80122358;

void iLeaveSwap(void)
{
    if (menuByte_80122358 == -1)
        menuByte_80122358 = 0;
}

/* SF3 unit: menu2_function_037c0 | MenuFunction_037C0 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
extern uint32_t menuFlags_801223F4;

int32_t iWhichCheat(int32_t index)
{
    if (menuFlags_801223F4 & 1) {
        if (index == 0)
            return 0;
        index--;
    }
    if ((menuFlags_801223F4 & 4) && index == 0)
        return 2;
    return -1;
}

/* SF3 unit: menu2_function_03814 | MenuFunction_03814 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuCount_8014F4A0=0x8014F4A0
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_8014A110=0x8014A110
// SYM menuItems_8014F778=0x8014F778
// SYM menuByte_801223E4=0x801223E4
// SYM MenuCallee_801481B0=0x801481B0
// SYM MenuCallee_80148DBC=0x80148DBC
// SYM MenuCallee_801477CC=0x801477CC
typedef struct MenuItem { int32_t type; void *text; int32_t extra; } MenuItem;
extern int32_t menuCount_8014F4A0;
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_8014A110(int32_t selection);
extern MenuItem menuItems_8014F778[];
extern uint8_t menuByte_801223E4;
extern void MenuCallee_801481B0(MenuItem *item, int32_t state, int32_t mode);
extern void MenuCallee_80148DBC(int32_t value);
extern void MenuCallee_801477CC(int32_t a, int32_t b);

void iMenuSetCheat(int32_t value)
{
    if (menuCount_8014F4A0 > 0) {
        if (!MenuCallee_8014A110(menuSelection_8014F1E8))
            MenuCallee_801481B0(&menuItems_8014F778[menuSelection_8014F1E8], menuByte_801223E4, 0);
        MenuCallee_80148DBC(value);
        if (!MenuCallee_8014A110(menuSelection_8014F1E8)) {
            MenuCallee_801481B0(&menuItems_8014F778[menuSelection_8014F1E8], menuByte_801223E4, 1);
            MenuCallee_801477CC(4, 10);
        } else {
            MenuCallee_801477CC(0, 4);
        }
    } else {
        MenuCallee_801477CC(4, 10);
    }
}

/* SF3 unit: menu2_function_03648 | MenuFunction_03648 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iMenuCheatRight(void)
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
        MenuCallee_801437B4(item, 1, 1);
        InitCallee_8008D21C(5, 2, 0, 0);
        status = MenuCallee_801455E0(menuSelection_8014AC40);
        if (status == 0) {
            menuEnabled_8011F694 = 1;
        }
        return 1;
    }
    return 0;
}

/* SF3 unit: menu2_i_menu_set_option | MenuFunction_036E4 iMenuSetOption */
#include "sf3/menu_peer_names.h"
#include "sf3/menu2_names.h"
/* SF3 retail BIN/MENU2.OVL +0x3990..+0x3C40: iMenuCheatLeft (152 bytes) and iMenuSetOption (536 bytes), linked as one 688-byte .text that is exactly the retail allocation (iMenuCheatLeft's former 8-byte alignment pad is gone). */
#include "sf2/recovered.h"

int32_t iMenuCheatLeft(void)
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

/* iMenuSetOption (MENU2 copy; SF2 twin iMenuSetOption): sound options item handler. Renamed labels: MenuFunction_03AB4->iMenuVolumeXA, MenuGlobal_80114920->MenuGlobal_80117688, iMenuSetOnOffItem->iMenuSetOnOffItem. */
/* iMenuSetOption: Sound options item handler: deselects the current volume slider (restoring the music excite level) or redraws the stereo on/off item, runs the generic item change, shows the matching instruction line, then selects the new slider and plays its preview (sfx, music or XA) or redraws the stereo item. */
void iMenuSetOption(int32_t button)
{
    struct MenuItem { int32_t unk0; int32_t unk4; void *text; };
    extern int32_t mCurItem;
    extern struct MenuItem mOptionMenuEntries[];
    extern uint8_t *MenuGlobal_80117688;
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void iMenuSelectSlider(uint8_t *slider, int32_t selected);
    extern void iMenuVolumeMusicStop(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    extern void iMenuVolumeSfx(void);
    extern void iMenuVolumeMusic(void);
    extern void iMenuVolumeXA(void);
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
        iMenuVolumeMusicStop();
        break;
    case 5:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 0);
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
            iMenuVolumeMusic();
            break;
        case 4:
            iMenuVolumeXA();
            break;
        }
        break;
    case 5:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 1);
        break;
    }
}

/* SF3 unit: menu2_function_03c40 | iMenuVolumeSfx */
#include "sf3/recovered.h"

// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_8008FFC4=0x8008FFC4
// SYM menuTime_801223B8=0x801223B8
// SYM menuState_8012D79C=0x8012D79C
// SYM SysPlaySong=0x8008FA58
// SYM MenuCallee_800681E0=0x800681E0
// SYM MenuCallee_80090028=0x80090028
// SYM MenuCallee_800907A4=0x800907A4
extern SfAddress menuBase_80117688;
extern void MenuCallee_8008FFC4(int32_t a);
extern uint32_t menuTime_801223B8;
extern SfAddress menuState_8012D79C;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, SfOffset4 *position);
extern uint32_t MenuCallee_800681E0(int32_t a);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_800907A4(void);

void iMenuVolumeSfx(void)
{
    uint32_t *timer = (uint32_t *)(uintptr_t)(menuBase_80117688 + 0x1E28C);

    MenuCallee_8008FFC4(0);
    if (*timer <= menuTime_801223B8) {
        const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
        SfOffset4 position = *(const SfOffset4 *)(uintptr_t)state[3];
        SysPlaySong(1, 27, 0, &position);
        *timer = menuTime_801223B8 + MenuCallee_800681E0(2);
    }
    if (MenuCallee_80090028())
        MenuCallee_800907A4();
}

/* SF3 unit: menu2_function_03d5c | MenuFunction_03D5C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM MenuCallee_8008FFC4=0x8008FFC4
// SYM MenuCallee_800908E4=0x800908E4
// SYM MenuCallee_80090028=0x80090028
// SYM MenuCallee_8008FCD8=0x8008FCD8
// SYM MenuCallee_80090408=0x80090408
extern void MenuCallee_8008FFC4(int32_t a);
extern void MenuCallee_800908E4(int32_t a);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_8008FCD8(int32_t a, int32_t b);
extern void MenuCallee_80090408(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);

void iMenuVolumeXA(void)
{
    MenuCallee_8008FFC4(0);
    MenuCallee_800908E4(2);
    if (!MenuCallee_80090028()) {
        MenuCallee_8008FCD8(1, 27);
        MenuCallee_80090408(0, 0, 0, 0, 80);
    }
}

/* SF3 unit: menu2_function_03dbc | MenuFunction_03DBC */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_8008F4F4=0x8008F4F4
// SYM MenuCallee_8008F4AC=0x8008F4AC
// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_80148520=0x80148520
// SYM MenuCallee_80090028=0x80090028
// SYM MenuCallee_8014A6AC=0x8014A6AC
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_8008F4F4(int32_t channel);
extern void MenuCallee_8008F4AC(int32_t channel, int32_t value);
extern SfAddress menuBase_80117688;
extern void MenuCallee_80148520(uint8_t *slider, int32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_8014A6AC(void);

void iMenuOptionVolumeChange(int32_t delta)
{
    int32_t channel = menuSelection_8014F1E8 - 2;
    int16_t value = MenuCallee_8008F4F4(channel) + delta;

    if (value <= 0)
        value = 1;
    if (value >= 128)
        value = 127;
    MenuCallee_8008F4AC(channel, value);
    {
        uint8_t *sliders = (uint8_t *)(uintptr_t)menuBase_80117688 + 27764;
        MenuCallee_80148520(sliders + channel * 112, value);
    }
    if (channel == 2 && !MenuCallee_80090028())
        MenuCallee_8014A6AC();
}

/* SF3 unit: menu2_function_03e8c | MenuFunction_03E8C */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM menuOptions_8014F2F0=0x8014F2F0
// SYM MenuCallee_8014A70C=0x8014A70C
// SYM MenuCallee_8014A590=0x8014A590
// SYM MenuCallee_8014A664=0x8014A664
// SYM MenuCallee_8014A6AC=0x8014A6AC
// SYM SysPlaySong=0x8008FA58
// SYM MenuCallee_8008F478=0x8008F478
// SYM MenuCallee_801481B0=0x801481B0
typedef struct MenuItem { int32_t type; void *text; int32_t extra; } MenuItem;
extern int32_t menuSelection_8014F1E8;
extern MenuItem menuOptions_8014F2F0[];
extern void MenuCallee_8014A70C(int32_t direction);
extern void MenuCallee_8014A590(void);
extern void MenuCallee_8014A664(void);
extern void MenuCallee_8014A6AC(void);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern void MenuCallee_8008F478(int32_t value);
extern void MenuCallee_801481B0(MenuItem *item, int32_t state, int32_t mode);

int32_t iMenuOptionChange(int32_t direction)
{
    MenuItem *item = &menuOptions_8014F2F0[menuSelection_8014F1E8];

    switch (menuSelection_8014F1E8) {
    case 2:
        MenuCallee_8014A70C(direction);
        MenuCallee_8014A590();
        return 1;
    case 3:
        MenuCallee_8014A70C(direction);
        MenuCallee_8014A664();
        return 1;
    case 4:
        MenuCallee_8014A70C(direction);
        MenuCallee_8014A6AC();
        return 1;
    case 5:
        SysPlaySong(5, 2, 0, 0);
        direction = direction > 0;
        MenuCallee_8008F478(direction);
        MenuCallee_801481B0(item, direction, 1);
        return 1;
    }
    return 0;
}

/* SF3 unit: menu2_i_menu_set_controller | iMenuSetController */
/* SF3 retail BIN/MENU2.OVL +0x3F90: iMenuSetController. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuSetController, SF2 637040a). SF3 reads the gobj joystick field at +0xF4 (SF2 +0xDC); its 15-entry jump table is checked at 0x80146C40. Renamed SF2-address labels: D_8012A90D->D_8012DB4D, D_8014AE0C->D_8014F390. */
#include "menu_controls.inc"

/* While edits are pending, keep navigation on the button rows and confirm
 * item. Dim the old selection before highlighting its replacement. */
void iMenuSetController(int32_t button)
{
    struct MenuText { int32_t string0; int32_t string1; int32_t string2; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t mCurItem;
    extern struct MenuItem D_8014F390[];
    extern uint8_t D_8012DB4D;
    extern uint8_t **gPlayerInfo;
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    struct MenuItem *item = &D_8014F390[mCurItem];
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
    else if (iControllerChanged()) {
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
    item = &D_8014F390[mCurItem];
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

/* SF3 unit: menu2_function_04d58 | MenuFunction_04D58 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
// SYM menuItems_8014F778=0x8014F778
// SYM menuTextA_8014FBD0=0x8014FBD0
// SYM menuTextB_8014FBD8=0x8014FBD8
// SYM menuByte_80121B78=0x80121B78
// SYM menuCount_8014F4A0=0x8014F4A0
typedef struct MenuItem { int32_t type; void *text; int32_t extra; } MenuItem;
extern uint32_t menuFlags_801223F4;
extern MenuItem menuItems_8014F778[];
extern uint8_t menuTextA_8014FBD0[];
extern uint8_t menuTextB_8014FBD8[];
extern uint8_t menuByte_80121B78;
extern int32_t menuCount_8014F4A0;

void iSetupCheat(void)
{
    MenuItem *item = menuItems_8014F778;
    uint32_t flags = menuFlags_801223F4;

    if (flags & 1) {
        item->type = 3;
        item->text = menuTextA_8014FBD0;
        item++;
    }
    if (menuByte_80121B78 && (flags & 4)) {
        item->type = 0;
        item->text = menuTextB_8014FBD8;
        item++;
    }
    menuCount_8014F4A0 = item - menuItems_8014F778;
}

/* SF3 unit: menu2_function_04e00 | MenuFunction_04E00 */
#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
// SYM menuMode_8014F4E0=0x8014F4E0

extern uint32_t menuFlags_801223F4;
extern int32_t menuMode_8014F4E0;

void MenuFunction_04E00(void)
{
    uint32_t flags = menuFlags_801223F4;
    if (flags & 4)
        menuMode_8014F4E0 = 8;
    else if (flags & 1)
        menuMode_8014F4E0 = 8;
}

/* SF3 unit: menu2_function_05500 | MenuFunction_05500 iSetupWeapon iWeaponLoader */
#include "sf3/menu_peer_names.h"
/* SF3 retail BIN/MENU2.OVL +0x4EC8..+0x53B8: iWeaponLoader (484 bytes) and iSetupWeapon (628) precede iMapLoadingDone (152) in this source: the 1,264-byte .text is exactly the retail allocation. iWeaponLoader and iSetupWeapon are the MENU placements (src/recovered/menu_menu_function_05500.c, from SF2 src/recovered/overlay_sweep_round14.c, MIT) with the MENU2 data; MENU2 streams 0xC000-byte weapon picture blocks (MENU 0x17000). */
#include "sf2/recovered.h"

/* iWeaponLoader, MENU2 placement of the MENU routine: chained weapon picture loader passed by iSetupWeapon as its stream callback. MENU2 stream size 0xC000 (MENU 0x17000). Renamed labels: D_80146D08->D_80146CC0, D_80146D14->D_80146CCC, MenuFunction_00F2C->iMenuSetupTextPointers, MenuGlobal_8014F6C4->MenuGlobal_8014F1EC. */
/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede iMapLoadingDone (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05098, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift); 40 pictures (SF2 34), special id 0x20 (SF2 0x17), 3000-byte palette copy +0xC20 -> +0x3B00 (SF2 2500, +0xAF0 -> +0x3200). Name from the SF2 SYPHON.MAP (iWeaponLoader). Renamed SF2-address labels: D_8013E6AA->D_80142EAA, D_801424E8->D_80146CC0, D_801424F4->D_80146CCC, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC. */
/* iWeaponLoader: Chained menu picture loader. For an index below 40 it uploads the picture already streamed into the work buffer (MenuGlobal_80117688+0x6C74) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 40 and above it copies the buffer into the palette area, runs iMenuSetupTextPointers over the 40 entries and sets flag 0x40. */
void iWeaponLoader(uint32_t index)
{
    struct HogName { int32_t word[3]; };
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F1EC;
    extern uint16_t POSITION;
    extern uint16_t D_80142EAA;
    extern struct HogName D_80146CC0;
    extern char D_80146CCC[];
    extern int32_t iGetWeaponID(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iMenuSetupTextPointers(int32_t count, uint8_t *dst, uint8_t *src);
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
        first = iGetWeaponID(0);
        texture[0] = buffer;
        EGSTextureCreate(texture);
        EGSTextureCreateSprite(texture, sprite, POSITION + 0x27, D_80142EAA - 0x56, 0, 0);
        EGSTextureLoad(texture);
        *(int32_t *)(sprite + 0x24) = 3;
        DrawSync(0);
        if (MenuGlobal_8014F1EC & 0x40)
            return;
        index++;
        do {
            id = iGetWeaponID(index);
            if (id != first) {
                if (id == 0x20)
                    *(struct HogName *)name = D_80146CC0;
                else
                    MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)buffer, 0xc000, index, (SfAddress)iWeaponLoader);
            } else
                ok = StreamHogBlock(D_80146CCC, (SfAddress)buffer, 0xc000, -1, (SfAddress)iWeaponLoader);
            if (!ok)
                return;
            index++;
        } while (id != first);
    } else {
        EGSMiscMemcpy(base + 0xc20, buffer, 0xbb8);
        iMenuSetupTextPointers(0x28, base + 0x3b00, base + 0xc20);
        MenuGlobal_8014F1EC |= 0x40;
    }
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05284, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift). Name from the SF2 SYPHON.MAP (iSetupWeapon). Renamed SF2-address labels: D_801424F4->D_80146CCC, D_801471E8->iWeaponLoader, D_8014AC48->D_8014F6C8, D_8014AFBC->D_8014FA44, D_8014B4E8->D_8014FF70, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupWeapon: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014FBB8 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader iWeaponLoader as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void iSetupWeapon(void);


void iMapLoadingDone(void);

/* iSetupWeapon, MENU2 placement of the MENU routine. MENU2 stream size 0xC000 (MENU 0x17000). Renamed labels: D_80146D14->D_80146CCC, MenuGlobal_8014F6C4->MenuGlobal_8014F1EC, D_8014F6C8->D_8014F1F0, D_8014FA44->D_8014F540, D_8014FF70->D_8014FA60, MenuSource_8014FBB8->MenuSource_8014F6A8. */
/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede iMapLoadingDone (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05098, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift); 40 pictures (SF2 34), special id 0x20 (SF2 0x17), 3000-byte palette copy +0xC20 -> +0x3B00 (SF2 2500, +0xAF0 -> +0x3200). Name from the SF2 SYPHON.MAP (iWeaponLoader). Renamed SF2-address labels: D_8013E6AA->D_80142EAA, D_801424E8->D_80146D08, D_801424F4->D_80146CCC, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC. */
/* iWeaponLoader: Chained menu picture loader. For an index below 40 it uploads the picture already streamed into the work buffer (MenuGlobal_80117688+0x6C74) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 40 and above it copies the buffer into the palette area, runs MenuFunction_00F2C over the 40 entries and sets flag 0x40. */
void iWeaponLoader(uint32_t index);


/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05284, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift). Name from the SF2 SYPHON.MAP (iSetupWeapon). Renamed SF2-address labels: D_801424F4->D_80146CCC, D_801471E8->iWeaponLoader, D_8014AC48->D_8014F1F0, D_8014AFBC->D_8014F540, D_8014B4E8->D_8014FA60, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iSetupWeapon: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014F6A8 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader iWeaponLoader as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void iSetupWeapon(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern uint8_t *gUseMsgs[][4];
    extern struct { uint8_t pad[0x1c]; uint8_t msg; uint8_t rest[7]; } gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F1EC;
    extern uint32_t D_8014F1F0;
    extern int32_t D_8014F540;
    extern uint8_t D_8014FA60[];
    extern char D_80146CCC[];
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
            e->c = &MenuSource_8014F6A8[id];
            e++;
            id = WeaponGetNextID(player, id);
        } while (id != first);
        D_8014F540 = e - mGenericMenuEntries;
        if (!(MenuGlobal_8014F1EC & 0x40)) {
            sprite = MenuGlobal_80117688 + 0x1dccc;
            D_8014F1F0 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014F1EC &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80117688 + 0x6c74), 0xc000, 0, (SfAddress)iWeaponLoader);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_80146CCC, (SfAddress)(MenuGlobal_80117688 + 0x6c74), 0xc000, -1, (SfAddress)iWeaponLoader))
            MenuGlobal_8014F1EC |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014FA60;
        mGenericMenuEntries[0].c = MenuSource_8014F6A8;
        D_8014F540 = 1;
    }
}

void iMapLoadingDone(void);

void iMapLoadingDone(void)
{
    extern SfAddress menuPool_8011F9C4;
    extern SfAddress menuBase_80114920;
    extern uint32_t menuFlags_8014AC44;
    extern SfAddress MenuCallee_80025C3C(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80144AFC(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80114920;
    uint8_t *source = base + 0x1DC74;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80025C3C((uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + 0x1DC9C) = first;
    second = MenuCallee_80025C3C(pool2, source2);
    flags = menuFlags_8014AC44;
    *(SfAddress *)(base + 0x1DCC8) = second;
    menuFlags_8014AC44 = flags | 0x80;
    MenuCallee_80144AFC(-1);
}

/* SF3 unit: menu2_function_053b8 | MenuFunction_053B8 */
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

    work[0] = base + 27764;
    sprite = (MenuSprite44 *)((uint8_t *)(uintptr_t)base + (index * 88 + 0x1DC74));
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

/* SF3 unit: menu2_preinitialize_map | iPreinitializeMap */
/* US retail MENU2 +0x54D0. */
#define MAP_TEXT_COUNT 5
#define MAP_STREAM_CAPACITY 0xC000
#include "menu_map_initializer.inc"

/* SF3 unit: menu2_i_setup_objectives | MenuFunction_06010 iSetupObjectives iSetupParameters */
#include "sf3/menu2_names.h"
/* SF3 retail BIN/MENU2.OVL +0x5B2C..+0x609C: iSetupObjectives (744 bytes), iSetupParameters (508) and iSetupBriefing (140), linked as one 1,392-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05C94, SF2 637040a). SF3 objective arrays have 11 entries, so the name words start at gObjectives+0xA4 (SF2 +0x98). Renamed SF2-address labels: D_8014AFFC->D_8014F580, D_8014B4E8->D_8014FA60, D_8014B610->D_8014FB8C, D_8014B614->D_8014FB90, D_8014B618->D_8014FB94, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iSetupObjectives: Objectives menu list builder. Writes a header entry (D_8014FB8C) into mGenericMenuEntries, then three passes over gObjectives' active bits: open objectives (active, not done, not failed), completed ones (active and done, not failed; a D_8014FB90 header before the first) and failed ones (active and failed; a D_8014FB94 header before the first). Each objective entry points at its name word at gObjectives+0x98+i*4 and takes two MenuSource words. If nothing was added, a D_8014FA60 placeholder is used. The entry count is stored in D_8014F580. */
void iSetupObjectives(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    typedef struct { int32_t count; uint32_t done; uint32_t failed; uint32_t active; uint8_t pad[0x94]; uint32_t names[1]; } Obj;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern Obj *gObjectives;
    extern uint8_t D_8014FB8C[];
    extern uint8_t D_8014FB90[];
    extern uint8_t D_8014FB94[];
    extern uint8_t D_8014FA60[];
    extern int32_t D_8014F580;
    Ent *e = mGenericMenuEntries;
    int32_t *src = MenuSource_8014F6A8;
    int32_t i;
    int32_t n;

    mGenericMenuEntries[0].a = 0;
    mGenericMenuEntries[0].c = src++;
    mGenericMenuEntries[0].b = D_8014FB8C;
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
                e->b = D_8014FB90;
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
                e->b = D_8014FB94;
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
        mGenericMenuEntries[1].b = D_8014FA60;
        mGenericMenuEntries[1].c = src;
    }
    D_8014F580 = e - mGenericMenuEntries;
}

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (iSetupParameters, SF2 branch claude/sf2-match-ovl 87b658e). Objective message table at gObjectives+0xF0 (SF2 +0xE0). Renamed labels: D_8014B01C->D_8014F5A0, D_8014B4E8->D_8014FA60, D_8014B61C->D_8014FB98, D_8014B620->D_8014FB9C, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iSetupParameters: Builds the generic menu entry list for the mission parameters page: a header entry, one entry per active incomplete objective, a second header plus one entry per completed objective, and a fallback entry when there are no objectives; stores the entry count. */
void iSetupParameters(void)
{
    struct Entry { int32_t type; void *text; void *data; };
    extern struct Entry mGenericMenuEntries[];
    extern uint8_t MenuSource_8014F6A8[];
    extern uint8_t *gObjectives;
    extern char *D_8014FB98;
    extern char *D_8014FB9C;
    extern char *D_8014FA60;
    extern int32_t D_8014F5A0;
    struct Entry *e = mGenericMenuEntries;
    uint8_t *src = MenuSource_8014F6A8;
    int32_t i;
    int32_t n;

    e->type = 0;
    e->text = &D_8014FB98;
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
                e->text = &D_8014FB9C;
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
        e->text = &D_8014FA60;
        e->data = src;
        e++;
    }
    D_8014F5A0 = e - mGenericMenuEntries;
}

/* SF3 MENU2 +0x6010: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_06178) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the menu-global flag at +16000 (SF2: +13672).
 * Renamed SF2-address labels: D_8014B03C->D_8014F5C0, MenuGlobal_80114920->MenuGlobal_80117688, MenuSource_8014B128->MenuSource_8014F6A8. */

/* iSetupBriefing: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
void iSetupBriefing(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern int32_t D_8014F5C0;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80117688 + 16000) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014F6A8[i];
        }
        m[3].c = &MenuSource_8014F6A8[3];
        m[3].a = 0;
        D_8014F5C0 = 4;
        m[3].b = &gBriefings[4];
    }
}

/* SF3 unit: menu2_function_06268 | MenuFunction_06268 iSetupCentering */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

/* iSetupCentering (MENU2 +0x609C, 460 bytes) is grouped with iSetupMapStandin (148 bytes): the 608-byte .text is exactly the retail allocation 0x609C-0x62FC. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_06204, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). Menu font at MenuGlobal+16000 (SF2 +13672). MENU2 has five centering strings. Name from the SF2 SYPHON.MAP (iSetupCentering). Renamed SF2-address labels: D_8014B1D8->D_8014F758, D_8014B634->D_8014FBB4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014B1B4->MenuGlobal_8014F734. */
/* iSetupCentering: Enters screen centering: switches interface mode, clears instructions, dims the six centering strings, adds a persistent prompt string and builds a Poly4F backdrop 5x4 pixels around its rectangle, marks the poly semi-transparent and adds it to the text camera, then saves the string handle and the current screen offset and sets bit 0 of MenuGlobal_80123666. Counterpart of iLeaveCentering. */
void iSetupCentering(void)
{
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t D_8014F758[];
    extern char *D_8014FBB4;
    extern int32_t MenuGlobal_8014F734;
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
    for (i = 0; i < 5; i++)
        TextSetStringIntensity(D_8014F758[i], 0, 0, 0);
    menu = MenuGlobal_80117688;
    string = TextAddPersistentString(D_8014FBB4, *menu + 0x3E80, 0, 0);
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
    MenuGlobal_8014F734 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80123666 |= 1;
}

// SYM menuIndex_8012E2C4=0x8012E2C4
// SYM menuChecks_80146AF8=0x80146AF8
// SYM menuText_8014F388=0x8014F388
// SYM menuYes_8014FBA0=0x8014FBA0
// SYM menuNo_8014FBA4=0x8014FBA4
typedef struct MenuCheck { int32_t unknown0; int32_t unknown4; int32_t enabled; int32_t (*check)(void); } MenuCheck;
extern int16_t menuIndex_8012E2C4;
extern MenuCheck menuChecks_80146AF8[];
extern void *menuText_8014F388;
extern int32_t menuYes_8014FBA0;
extern int32_t menuNo_8014FBA4;

void iSetupMapStandin(void)
{
    MenuCheck *check = &menuChecks_80146AF8[menuIndex_8012E2C4];
    int32_t ok;
    if (menuIndex_8012E2C4 < 19) {
        if (check->enabled) {
            if (check->check)
                ok = check->check();
            else
                ok = 1;
        } else {
            ok = 0;
        }
        if (ok) {
            menuText_8014F388 = &menuYes_8014FBA0;
            return;
        }
    }
    menuText_8014F388 = &menuNo_8014FBA4;
}

/* SF3 unit: menu2_function_062fc | MenuFunction_062FC */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
// SYM menuItem_8014F778=0x8014F778
// SYM menuByte_801223E4=0x801223E4
// SYM MenuCallee_801481B0=0x801481B0
// SYM menuCount_8014F4A0=0x8014F4A0
// SYM MenuCallee_80147988=0x80147988
extern uint32_t menuFlags_801223F4;
extern uint8_t menuItem_8014F778[];
extern uint8_t menuByte_801223E4;
extern void MenuCallee_801481B0(uint8_t *item, int32_t state, int32_t mode);
extern int32_t menuCount_8014F4A0;
extern void MenuCallee_80147988(int32_t a, int32_t b, int32_t c, int32_t d);

void iInitializeCheat(void)
{
    int32_t count = 0;
    if (menuFlags_801223F4 & 1) {
        count = 1;
        MenuCallee_801481B0(menuItem_8014F778, menuByte_801223E4, 0);
    }
    if (menuFlags_801223F4 & 4)
        count++;
    menuCount_8014F4A0 = count;
    if (count == 0)
        MenuCallee_80147988(0, 0, 0, 0);
}

/* SF3 unit: menu2_initialize_option | iInitializeOption */
#include "sf3/recovered.h"

void iInitializeOption(void)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern uint8_t MenuGlobal_8014ADA8;
    extern int32_t MenuCallee_8008CCB8(int32_t index);
    extern void MenuCallee_801438E0(uint8_t *entry, int32_t id, int32_t size, int32_t value);
    extern int32_t MenuCallee_8008CC64(void);
    extern void MenuCallee_801437B4(uint8_t *destination, uint8_t value, int32_t option);
    int32_t index = 0;
    int32_t id = -0x3A;
    int32_t offset = 0;
    MenuGlobal_8014AC44 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + 0x6C74);
        int32_t value = MenuCallee_8008CCB8(index++);
        MenuCallee_801438E0(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_801437B4(&MenuGlobal_8014ADA8, MenuCallee_8008CC64(), 0);
}

/* SF3 unit: menu2_initialize_level | iInitializeLevel */
#include "sf3/recovered.h"

void iInitializeLevel(void)
{
    typedef struct MenuLevelEntry { SfAddress flag, first, second; } MenuLevelEntry;
    extern MenuLevelEntry MenuTable_8014B288;
    extern uint32_t MenuSource_8014B128;
    extern uint32_t MenuSource_801385D4;
    extern int16_t MenuShort_8012B02C;
    extern int32_t MenuGlobal_8014AC40;
    MenuLevelEntry *entry;
    uint32_t *first;
    uint32_t *second;
    int32_t index;
    entry = &MenuTable_8014B288;
    index = 0;
    second = &MenuSource_8014B128;
    first = &MenuSource_801385D4;
    do {
        entry->flag = 0;
        entry->first = (SfAddress)(uintptr_t)first;
        entry->second = (SfAddress)(uintptr_t)second;
        entry++;
        second++;
        index++;
        first++;
    } while (index < 19);
    MenuGlobal_8014AC40 = MenuShort_8012B02C;
}

/* SF3 unit: menu2_i_initialize_controller | iInitializeController */
/* SF3 retail BIN/MENU2.OVL +0x649C: iInitializeController. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iInitializeController, SF2 637040a). SF3 reads the gobj joystick field at +0xF4 (SF2 +0xDC). Renamed SF2-address labels: D_8012A90D->D_8012DB4D, D_8014AE0C->D_8014F390, D_8014B0E0->D_8014F65C, D_8014B638->D_8014FBB8. */
#include "menu_controls.inc"

/* Snapshot the active bindings before choosing a preset label. Edits stay
 * in the menu copy until confirmation. */
void iInitializeController(void)
{
    struct MenuText { int32_t unk0; int32_t string; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t gJoyMap[];
    extern uint8_t D_8014F65C[];
    extern struct MenuItem D_8014F390[];
    extern char *D_8014FBB8[];
    extern char *gButtonStrings[];
    extern uint8_t D_8012DB4D;
    extern uint8_t **gPlayerInfo;
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    int32_t i;
    int32_t string;
    char **buttons;
    struct MenuItem *item;

    for (i = 0; i < MENU_BUTTON_COUNT; i++)
        D_8014F65C[i] = gJoyMap[i];
    string = iGetControllerConfig();
    item = D_8014F390;
    D_8014F390[3].text->string = TextReplaceString(D_8014F390[3].text->string, D_8014FBB8[string]);
    iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
    item++;
    iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 0);
    iMenuSetOnOffItem(item + 1, D_8012DB4D, 0);
    for (i = 0, buttons = gButtonStrings; i < 9; i++) {
        int32_t map = D_8014F65C[i];
        /* Register hint: retail keeps the replaced string handle in s0 and the item offset in s1. */
        register int32_t handle __asm__("$16");
        if (map >= 0) {
            handle = TextReplaceString(D_8014F390[map + 5].text->string, *buttons);
            TextSetStringJustification(handle, 0);
            D_8014F390[map + 5].text->string = handle;
        }
        buttons++;
    }
}

/* SF3 unit: menu2_i_flash_map_markers | iFlashMapMarkers */
/* SF3 retail BIN/MENU2.OVL +0x6660: iFlashMapMarkers (816 bytes); its .text is exactly the retail allocation. Written for SF3 from the retail disassembly (no SF1/SF2 source; SF2 MENU +0x68C0, 744 bytes, is the uncredited SF2 counterpart, shape 0.805). */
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

/* SF3 unit: menu2_function_06990 | MenuFunction_06990 iMenuMoveCursor */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM MenuCallee_8014E74C=0x8014E74C
// SYM MenuCallee_8002D364=0x8002D364
// SYM MenuCallee_8002ACBC=0x8002ACBC
extern uint8_t menuIndex_8014F47C;
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern MenuPair menuTable_8014F8F8[];
extern void MenuCallee_8014E74C(void);
extern void MenuCallee_8002D364(void);
extern void MenuCallee_8002ACBC(int32_t value, int32_t a, int32_t b);

void iCheckForSwappedCD(void)
{
    int32_t value = menuTable_8014F8F8[menuIndex_8014F47C - 1].second;
    MenuCallee_8014E74C();
    MenuCallee_8002D364();
    MenuCallee_8002ACBC(value, 1, 1);
}

/* iMenuMoveCursor (MENU2 +0x69EC, 772 bytes) is grouped with iCheckForSwappedCD (92 bytes): the 864-byte .text is exactly the retail allocation 0x6990-0x6CF0. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuMoveCursor, SF2 637040a). Cursor POLY_G4 xy words at MenuGlobal+0x6C20.. (SF2 +0x5F48..). Renamed SF2-address labels: D_8014B1C0->D_8014F740, D_8014B1C8->D_8014F748, MenuGlobal_80114920->MenuGlobal_80117688. */
/* iMenuMoveCursor: Eases the four menu selection-cursor rectangle components (x, y, w, h in 10.6 fixed point at D_8014F740) toward mSelectionRect: while the distance exceeds half the per-component step it adds the step, otherwise it snaps to the target and clears the step. Then writes the rectangle as the four xy words of the cursor POLY_G4 at MenuGlobal_80117688+0x5F40. */
void iMenuMoveCursor(void)
{
    #define ABS(x) ((x) < 0 ? -(x) : (x))
    #define MOVE_CURSOR(i)                                          \
        if (ABS(D_8014F748[i] / 2) < ABS(mSelectionRect[i] - D_8014F740[i])) \
            D_8014F740[i] += D_8014F748[i];                                       \
        else {                                                      \
            D_8014F748[i] = 0;                                             \
            D_8014F740[i] = mSelectionRect[i];                             \
        }
    extern int16_t mSelectionRect[];
    extern int16_t D_8014F740[];
    extern int16_t D_8014F748[];
    extern uint8_t *MenuGlobal_80117688;
    int32_t half;
    int32_t x, y, x2, y2;
    uint8_t *base;

    MOVE_CURSOR(0)
    MOVE_CURSOR(1)
    MOVE_CURSOR(2)
    MOVE_CURSOR(3)
    x = D_8014F740[0] >> 6;
    y = D_8014F740[1] >> 6;
    x2 = x + (D_8014F740[2] >> 6);
    y2 = y + (D_8014F740[3] >> 6);
    base = MenuGlobal_80117688;
    *(uint32_t *)(base + 0x6c20) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c30) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c28) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + 0x6c38) = (x2 & 0xffff) | (y2 << 16);
}

/* SF3 unit: menu2_i_menu_text_finally_here | iMenuAllocate iMenuJoystickHandle iMenuStart iMenuTextFinallyHere */
#include "sf3/menu_peer_names.h"
#include "sf3/menu2_names.h"
/* These two imports already use their map spellings. */
#undef iMenuQuery
#undef iMenuAbortGame
/* SF3 retail BIN/MENU2.OVL +0x6D1C..+0x7DFC: iMenuJoystickHandle (2,780 bytes), iMenuTextFinallyHere (396), iMenuAllocate (944) and iMenuStart (200), linked as one 4,320-byte .text that is exactly the retail allocation. iMenuJoystickHandle is ported from the SF2 reconstruction (src/recovered/overlay_claude_co1.c, SF2 branch claude/sf2-match-ovl a9e5897, MIT); iMenuTextFinallyHere and iMenuAllocate are the MENU placements (src/recovered/menu_i_menu_text_finally_here.c, from SF2 src/recovered/overlay_menu_ovlb7.c, MIT) with the MENU2 data; iMenuStart is the MENU2 placement of iMenuStart. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_claude_co1.c (iMenuJoystickHandle, SF2 branch claude/sf2-match-ovl a9e5897). MENU2: two cheat sequences (SF2 three), scroll-repeat items 2-4 of menu 3 (SF2 4-6). iMenuJoystickHandle: menu joystick handler (pad polling with unplug/replug handling, edge detection, direction dispatch to the mode callbacks, key repeat and the cheat key sequences). Renamed labels: D_8014B0BC->D_8014F640, D_8014B0C8->D_8014F648, D_8014B110->D_8014F690, D_8014B114->D_8014F694, D_8014B118->D_8014F698, D_8014B11A->D_8014F69A, D_8014B11C->D_8014F69C, D_8014B11E->D_8014F69E, D_8014B120->D_8014F6A0, MenuCallee_801434C8->iMenuPopMenu, MenuCallee_8014A1AC->iMenuStop, MenuGlobal_8014AEF8->MenuGlobal_8014F47C, func_801461A8->func_8014AC3C, iChangeQuery_menu->iChangeQuery, iExecuteMain->iExecuteMain, iMenuOptionChange->iMenuOptionChange. */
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
    extern int32_t D_8014F694;
    extern uint16_t D_8014F698;
    extern uint16_t D_8014F69A;
    extern uint16_t D_8014F69C;
    extern uint16_t D_8014F69E;
    extern uint16_t D_8014F6A0;
    extern int32_t D_8014F690;
    extern uint8_t MenuGlobal_8014F47C;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct MenuMode mMenuModes[];
    extern int16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern struct Cheat D_8014F640[];
    extern uint32_t D_8014F648[];
    extern uint32_t gCheatInfo;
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
    extern void func_8014AC3C(uint16_t pressed);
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
            if (D_8014F694 == 0)
                iMenuQueryJoystickMissing(1);
            D_8014F694 |= 2;
        } else if (D_8014F694 & 2) {
            if (pad->buttons != 0) {
                D_8014F694 &= ~2;
                if (D_8014F694 == 0)
                    goto restart;
                iMenuQueryJoystickMissing(0);
            }
        } else
            buttons = pad->buttons;
    }
    EGSDeviceControllerRead(&pad, 0);
    if (pad->status == 0xff) {
        if (D_8014F694 == 0)
            iMenuQueryJoystickMissing(0);
        D_8014F694 |= 1;
    } else if (D_8014F694 & 1) {
        if (pad->buttons != 0) {
            D_8014F694 &= ~1;
            if (D_8014F694 == 0)
                goto restart;
            iMenuQueryJoystickMissing(1);
        }
    }
    if (D_8014F694 != 0)
        return;
    buttons |= pad->buttons;
    if (gSystemTick[0] == mMenuChangeTime) {
        D_8014F698 = buttons;
        return;
    }
    if (!(D_8014F698 & buttons))
        pressed = buttons & ~D_8014F698;
    else
        pressed = 0;
    if (BIT_ARRAY_TEST(&pressed, 11) || (BIT_ARRAY_TEST(&pressed, 4) && !MenuGlobal_8014F47C)) {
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
                handled = iMenuOptionChange(D_8014F6A0);
            if (dir == 1)
                handled = iMenuOptionChange(-D_8014F6A0);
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
                while (MenuGlobal_8014F47C)
                    iMenuPopMenu();
                if (mMenuMode != 0)
                    iMenuSetMenu(0);
            }
        }
        D_8014F69A = 0;
        if (mMenuMode == 4)
            func_8014AC3C(pressed);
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
        if (D_8014F698 != 0 || D_8014F690 == dir) {
            D_8014F698 = buttons;
            if (D_8014F69E < ++D_8014F69A) {
                D_8014F69A = 0;
                if (mMenuMode == 3 && mCurItem >= 2 && mCurItem < 5)
                    D_8014F69C++;
                D_8014F698 &= 0xfff;
            }
            if (D_8014F69C >= 5) {
                if (D_8014F69E != 0) {
                    D_8014F69C = 0;
                    D_8014F69E--;
                } else
                    D_8014F6A0 = (D_8014F69C >> 4) + 2;
            }
        } else {
            D_8014F698 = buttons;
            D_8014F69A = 0;
            D_8014F69C = 0;
            D_8014F6A0 = 1;
            D_8014F690 = dir;
            if (mMenuMode == 11)
                D_8014F69E = 1;
            else if (dir == 1 || dir == 2) {
                if (mMenuMode == 3 && mCurItem >= 2 && mCurItem < 5)
                    D_8014F69E = 1;
                else
                    D_8014F69E = 0xffff;
            } else
                D_8014F69E = 6;
        }
    } else {
        D_8014F698 = buttons;
        D_8014F690 = 0;
        D_8014F69C = 0;
    }
    for (i = 0; i < 2; i++) {
        cheat = &D_8014F640[i];
        if (mMenuMode == cheat->mode && mCurItem == cheat->item && buttons == cheat->buttons) {
            SysPlaySong(5, 0, 0, 0);
            SysPlaySong(5, 1, 0, 0);
            gCheatInfo |= D_8014F648[i];
        }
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
    for (i = 0; i < 5; i++, entry++) {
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

/* iMenuAllocate (name by SF2 SYPHON.MAP order; the MENU placement is iMenuAllocate): allocates the menu work area, streams the menu HOG block with iMenuTextFinallyHere as the completion callback, and builds the text windows, frame lines and plasma. MENU2 streams 0xC000 bytes (MENU 0x17000) and draws five frame-line rows (MENU six). Renamed labels: D_80146D7C->D_80146D34, D_80146D8C->D_80146D44. */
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
    extern char D_80146D34[];
    extern char D_80146D44[];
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
    sprintf(name, D_80146D34, gLevelNames[MenuShort_8012E2C4]);
    header = LevelGetMenuHogHeader();
    *(uint32_t *)(base + 0x6c70) = header;
    OpenHogForStreaming(name, (SfHogSectorHeaderView *)header);
    StreamHogBlock(D_80146D44, (SfAddress)(base + 0x6c74), 0xc000, -1,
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
    for (row = 0, top = 10, bottom = 21; row < 5; top += 16, row++, bottom += 16) {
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
    extern uint8_t MenuGlobal_80120906;
    extern SfAddress MenuGlobal_8011F668;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC34;
    extern int32_t MenuGlobal_8014AC38;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014B0D8;
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014B1B4;
    extern int32_t MenuGlobal_8014AEF4;
    extern int32_t MenuGlobal_8014AC40;
    extern uint8_t MenuGlobal_8014AEF8;
    extern SfAddress MenuGlobal_8014AEE4;
    extern void MenuCallee_80022428(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void MenuCallee_8008D7A0(int32_t value);
    int32_t minus_one;
    int32_t ten;
    SfAddress value;
    *(uint16_t *)&MenuGlobal_80120906 = (*(uint16_t *)&MenuGlobal_80120906 & ~1) | 0x80;
    MenuCallee_80022428(2, 0, 0, 0);
    MenuCallee_80022428(2, 4, 0, 0);
    MenuCallee_8008D7A0(1);
    minus_one = -1;
    value = MenuGlobal_8011F668;
    ten = 10;
    MenuGlobal_8014AC30 = minus_one;
    MenuGlobal_8014AC34 = minus_one;
    MenuGlobal_8014AC38 = minus_one;
    MenuGlobal_8014AC3C = minus_one;
    MenuGlobal_8014B0D8 = ten;
    MenuGlobal_8014B0DC = ten;
    MenuGlobal_8014B1B4 = minus_one;
    MenuGlobal_8014AEF4 = 0;
    MenuGlobal_8014AC40 = 0;
    MenuGlobal_8014AEF8 = 0;
    MenuGlobal_8014AEE4 = value;
}

/* SF3 unit: menu2_i_menu_stop | iMenuStop */
/* SF3 retail BIN/MENU2.OVL +0x7DFC: iMenuStop (1,092 bytes). Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0805C). iMenuStop, MENU2 placement (five item poly rows). Renamed labels: D_8011F1E0->D_80121F14, D_80136B4C->D_8013A6E0, D_80142188->D_80146988, D_801423FC->D_80146C34, D_8014AC48->D_8014F1F0, D_8014AEEC->D_8014F470, MenuCallee_801434C8->iMenuPopMenu, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuGlobal_8014AC34->MenuGlobal_8014F1DC, MenuGlobal_8014AC38->MenuGlobal_8014F1E0, MenuGlobal_8014AC3C->MenuGlobal_8014F1E4, MenuGlobal_8014AEE4->MenuGlobal_8014F468, MenuGlobal_8014B1B4->MenuGlobal_8014F734. */
/* iMenuStop: MENU overlay shutdown: forces the interface off, plays the exit cue, removes the pending query string, runs the current mode's leave handler (or the highlighted item's when on the top menu) once the change delay has elapsed, deletes every menu poly from the text camera, removes the four text windows, frees the packet area, pops the system state, restores the saved background, restreams any VRAM pages the menu evicted, and returns the interface to mode 1. */
void iMenuStop(void) {
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t MenuGlobal_8014F734[];
    extern char D_80146C34[];
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014F470[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern int32_t MenuGlobal_8014F1D8;
    extern int32_t MenuGlobal_8014F1DC;
    extern int32_t MenuGlobal_8014F1E0;
    extern int32_t MenuGlobal_8014F1E4;
    extern int32_t MenuGlobal_8014F468;
    extern int32_t D_8014F1F0;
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
    if (MenuGlobal_8014F734[0] != -1) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014F734[0], D_80146C34));
        MenuGlobal_8014F734[0] = -1;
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
        else if (mode == 0 && modes[D_8014F470[mCurItem]].leave != 0)
            modes[D_8014F470[mCurItem]].leave(0xE);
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
    for (p = base + 0x69D0; p < base + 0x6BB0; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    EGSDisplayDeletePoly(cam, base + 0x6C10);
    for (p = base + 0x1E290; p < base + 0x1E2B0; p += 0x20)
        EGSDisplayDeletePoly(cam, p);
    TextRemoveWindowNow(MenuGlobal_8014F1D8);
    TextRemoveWindowNow(MenuGlobal_8014F1DC);
    TextRemoveWindowNow(MenuGlobal_8014F1E0);
    TextRemoveWindowNow(MenuGlobal_8014F1E4);
    MenuGlobal_8014F468 = -1;
    mMenuChangeTime = -1;
    TextActivateAllWindows(1);
    EGSDisplayPacketAreaFree();
    SysStatePop();
    DrawSync(0);
    LoadImage(D_80146988, base + 0x1E2B0);
    if (D_8014F1F0 & 0x80) {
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
    if (D_8014F1F0 & 0x40) {
        StreamVramPage(0xE, 0);
        StreamVramPage(0xF, 0);
        StreamVramPage(0x1D, 0);
        StreamVramPage(0x1E, 0);
    }
    MenuGlobal_80123666 = (MenuGlobal_80123666 | 1) & ~0x80;
    InterfaceSetMode(0, 1);
}

/* SF3 unit: menu2_update | MenuExecute iMenuGenericStart */
#include "sf3/recovered.h"

/* iMenuGenericStart (MENU2 +0x82D8, 1108 bytes) is grouped with MenuExecute (+0x872C, 348 bytes): the 1,456-byte .text is exactly the retail allocation 0x82D8-0x8888. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0852C, SF2 637040a). Menu font at MenuGlobal+16000 (SF2 +13672). Name from the SF2 SYPHON.MAP (iMenuGenericStart, 1108 bytes). Renamed SF2-address labels: D_80142580->D_80146D58, D_8014AEEC->D_8014F470, D_8014B4D8->D_8014FA50, D_8014B578->D_8014FAF4, D_8014B580->D_8014FAFC, D_8014B5A8->D_8014FB24, D_8014B5C4->D_8014FB40, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iMenuGenericStart: MENU overlay mode text builder: clears the menu string-ticket pool, picks the current mode (or the mode mapped from the current item), runs its init hook when restarting, skips used font slots for mode 10, then for each entry from the start index builds one to three strings by entry type (plain, dashed, on/off or slider pairs via iCreateMultiString, fixed labels), adds them to the menu text window, records their tickets and advances the font cursor; it truncates the mode on a full window and finally runs the mode's done and enter hooks. */
void iMenuGenericStart(int32_t start)
{
    extern void iCreateMultiString(int32_t count, char *buffer, char **locations, ...);
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F1D8;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014F470[];
    extern int32_t MenuSource_8014F6A8[];
    extern char *D_8014FA50[4];
    extern char *D_8014FAF4[2];
    extern char D_80146D58[];
    extern char *D_8014FB40;
    extern char *D_8014FAFC;
    extern char *D_8014FB24[3];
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
    if (MenuGlobal_8014F1D8 == -1)
        return;
    for (i = 34; i >= 0; i--)
        MenuSource_8014F6A8[i] = -1;
    {
        int32_t index;
        if (mode == 0)
            index = D_8014F470[mCurItem];
        else
            index = mode;
        m = &mMenuModes[index];
    }
    if (start < 0) {
        if (m->init != 0)
            m->init();
        start = 0;
    }
    window = MenuGlobal_8014F1D8;
    if (mode == 10 || (mode == 0 && D_8014F470[mCurItem] == 10)) {
        while ((font++)->word[0] != 0)
            ;
        font--;
    }
    entry = &m->entries[start];
    if (entry != 0) {
        cursor = MenuSource_8014F6A8;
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
                strs[0] = D_80146D58;
                n = 2;
                strs[1] = *entry->text;
                break;
            case 2:
                if (entry->text != 0) {
                    n = 3;
                    iCreateMultiString(2, buffer, &strs[1], D_8014FA50[3], D_8014FA50[2]);
                } else {
                    n = 2;
                    iCreateMultiString(2, buffer, &strs[0], D_8014FA50[3], D_8014FA50[2]);
                }
                break;
            case 3:
                if (entry->text != 0) {
                    n = 3;
                    iCreateMultiString(2, buffer, &strs[1], D_8014FA50[1], D_8014FA50[0]);
                } else {
                    n = 2;
                    iCreateMultiString(2, buffer, &strs[0], D_8014FA50[1], D_8014FA50[0]);
                }
                break;
            case 4:
                iCreateMultiString(2, buffer, &strs[1], D_8014FAF4[1], D_8014FAF4[0]);
                n = 3;
                break;
            case 5:
                n = 2;
                strs[1] = D_8014FB40;
                break;
            case 6:
                n = 2;
                strs[1] = D_8014FAFC;
                break;
            case 7:
                n = 3;
                strs[0] = D_8014FB24[0];
                strs[1] = D_8014FB24[1];
                strs[2] = D_8014FB24[2];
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

// SYM menuTime_801223B8=0x801223B8
// SYM menuNextUpdate_8014F468=0x8014F468
// SYM menuEndTime_8014F46C=0x8014F46C
// SYM menuWord_8014F478=0x8014F478
// SYM menuTables_8014F484=0x8014F484
// SYM menuFlag_801219AC=0x801219AC
// SYM menuBase_80117688=0x80117688
// SYM mCursorStep=0x8014F748
// SYM MenuCallee_8014E684=0x8014E684
// SYM MenuCallee_80062D10=0x80062D10
// SYM MenuCallee_8014E2D4=0x8014E2D4
// SYM MenuCallee_8014EC28=0x8014EC28
// SYM MenuCallee_8014D33C=0x8014D33C
// SYM MenuCallee_800C54EC=0x800C54EC
// SYM MenuCallee_8014D66C=0x8014D66C
// SYM MenuCallee_800AA6AC=0x800AA6AC
// SYM MenuCallee_8005DC60=0x8005DC60
typedef struct MenuSlotTable { uint8_t unknown0[24]; void (*update)(void); uint8_t unknown28[4]; } MenuSlotTable;
extern uint32_t menuTime_801223B8;
extern uint32_t menuNextUpdate_8014F468;
extern uint32_t menuEndTime_8014F46C;
extern int32_t menuWord_8014F478;
extern MenuSlotTable menuTables_8014F484[];
extern int32_t menuFlag_801219AC;
extern SfAddress menuBase_80117688;
extern int32_t mCursorStep[2];
extern void MenuCallee_8014E684(void);
extern void MenuCallee_80062D10(int32_t a, int32_t b);
extern void MenuCallee_8014E2D4(void);
extern void MenuCallee_8014EC28(int32_t a);
extern void MenuCallee_8014D33C(void);
extern void MenuCallee_800C54EC(uint8_t *fade);
extern void MenuCallee_8014D66C(void);
extern void MenuCallee_800AA6AC(void);
extern void MenuCallee_8005DC60(void);

void MenuExecute(void)
{
    uint8_t *fade;

    if (menuTime_801223B8 < menuNextUpdate_8014F468)
        MenuCallee_8014E684();
    if (!menuFlag_801219AC) {
        MenuCallee_80062D10(0, 8);
        MenuCallee_8014E2D4();
    }
    if (menuTime_801223B8 == menuEndTime_8014F46C) {
        MenuCallee_8014EC28(-1);
    } else if (menuEndTime_8014F46C < menuTime_801223B8) {
        if (menuTables_8014F484[menuWord_8014F478].update)
            menuTables_8014F484[menuWord_8014F478].update();
    }
    if (!(menuTime_801223B8 < menuNextUpdate_8014F468)) {
        fade = (uint8_t *)(uintptr_t)(menuBase_80117688 + 0x1E6B0);
        if (mCursorStep[0] || mCursorStep[1])
            MenuCallee_8014D33C();
        MenuCallee_800C54EC(fade);
        if (*fade != 26)
            *fade = (*fade + 26) >> 1;
        MenuCallee_8014D66C();
        MenuCallee_800AA6AC();
        MenuCallee_8005DC60();
    }
}


/* SF3 unit: menu2_briefing_entries | MenuFunction_06010 */
#include "sf3/menu2_names.h"
/* PAL member of src/recovered/menu2_i_setup_objectives.c, adapted from SF2 overlay_sweep_round11.c (MIT). */
#include <stdint.h>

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

    if (*(int32_t *)(MenuGlobal_80117688 + (0x3E80 + PAL_ENTRY_SHIFT)) == 0) {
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

/* SF3 unit: menu2_function_02130 | MenuFunction_02130 */
#include "sf3/menu2_names.h"
/* PAL builds: the same routine as src/recovered/menu2_function_02130.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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
        uint8_t *entry = (uint8_t *)(uintptr_t)menuBase_80117688 + (index * 44 + (0x1DCCC + SF3_PAL_MENU_DELTA_B));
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
/* PAL builds: the same routine as src/recovered/menu2_function_02210.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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
    SfAddress *list = (SfAddress *)(uintptr_t)(menuBase_80117688 + (15104 + SF3_PAL_MENU_DELTA_A));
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

/* SF3 unit: menu2_function_03c40 | iMenuVolumeSfx */
/* PAL builds: the same routine as src/recovered/menu2_function_03c40.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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
    uint32_t *timer = (uint32_t *)(uintptr_t)(menuBase_80117688 + (0x1E28C + SF3_PAL_MENU_DELTA_B));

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

/* SF3 unit: menu2_function_03dbc | MenuFunction_03DBC */
#include "sf3/menu2_names.h"
/* PAL builds: the same routine as src/recovered/menu2_function_03dbc.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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
        uint8_t *sliders = (uint8_t *)(uintptr_t)menuBase_80117688 + (27764 + SF3_PAL_MENU_DELTA_B);
        MenuCallee_80148520(sliders + channel * 112, value);
    }
    if (channel == 2 && !MenuCallee_80090028())
        MenuCallee_8014A6AC();
}

/* SF3 unit: menu2_function_053b8 | MenuFunction_053B8 */
/* PAL builds: the same routine as src/recovered/menu2_function_053b8.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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

    work[0] = base + (27764 + SF3_PAL_MENU_DELTA_B);
    sprite = (MenuSprite44 *)((uint8_t *)(uintptr_t)base + (index * 88 + (0x1DC74 + SF3_PAL_MENU_DELTA_B)));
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

/* SF3 unit: menu2_function_05500 | MenuFunction_05500 */
#include "sf3/menu_peer_names.h"
/* PAL builds: the same routine as src/recovered/menu2_function_05500.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

void iMapLoadingDone(void)
{
    extern SfAddress menuPool_8011F9C4;
    extern SfAddress menuBase_80114920;
    extern uint32_t menuFlags_8014AC44;
    extern SfAddress MenuCallee_80025C3C(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80144AFC(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80114920;
    uint8_t *source = base + (0x1DC74 + SF3_PAL_MENU_DELTA_B);
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80025C3C((uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + (0x1DC9C + SF3_PAL_MENU_DELTA_B)) = first;
    second = MenuCallee_80025C3C(pool2, source2);
    flags = menuFlags_8014AC44;
    *(SfAddress *)(base + (0x1DCC8 + SF3_PAL_MENU_DELTA_B)) = second;
    menuFlags_8014AC44 = flags | 0x80;
    MenuCallee_80144AFC(-1);
}

/* SF3 unit: menu2_i_change_main | iChangeMain */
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

/* SF3 unit: menu2_i_change_map | iChangeMap */
/* PAL menu-state layout. The original notes below describe the US source. */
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
    win = base + (0x6c40 + SF3_PAL_MENU_DELTA_B);
    font = base + (0x3e80 + PAL_ENTRY_SHIFT);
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
        quad = base + (mCurItem * 64 + (0x1dfcc + SF3_PAL_MENU_DELTA_B));
        *(int16_t *)(quad + 4) = 0;
    }
    if (old >= 0) {
        entry = &map->items[old];
        bits = *entry;
        if ((bits & 0x3ffff00) != 0x1509c00
            && (!(bits & 0xf0) || !map->check || ((bits >> 4) & 0xf) == map->current())) {
            quad = base + (old * 64 + (0x1dfcc + SF3_PAL_MENU_DELTA_B));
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
/* PAL menu-state layout. The original notes below describe the US source. */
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
    uint8_t *sprites = *base + (0x1dccc + SF3_PAL_MENU_DELTA_B);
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
        font = *base + (0x5760 + PAL_ROUNDS_SHIFT);
        strcpy(text, D_8014FBC4);
        WeaponMakeRoundsString(player, weapon, text + PAL_ROUNDS_PREFIX);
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

/* SF3 unit: menu2_i_leave_centering | iLeaveCentering */
/* PAL menu-state layout. The original notes below describe the US source. */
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
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80117688 + (0x1E290 + SF3_PAL_MENU_DELTA_B));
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

/* SF3 unit: menu2_i_menu_allocate | iMenuAllocate */
/* PAL member of src/recovered/menu2_i_menu_text_finally_here.c, adapted from SF2 overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

extern void iMenuTextFinallyHere(void);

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

    base = EGSDisplayPacketAreaMalloc((0x1eebc + SF3_PAL_MENU_DELTA_B));
    ((SfMenuIfaceView *)gInterface)->menu = (SfAddress)base;
    sprintf(name, D_80146D34, gLevelNames[MenuShort_8012E2C4]);
    header = LevelGetMenuHogHeader();
    *(uint32_t *)(base + (0x6c70 + SF3_PAL_MENU_DELTA_B)) = header;
    OpenHogForStreaming(name, (SfHogSectorHeaderView *)header);
    StreamHogBlock(D_80146D44, (SfAddress)(base + (0x6c74 + SF3_PAL_MENU_DELTA_B)), 0xc000, -1,
                   (SfAddress)iMenuTextFinallyHere);
    *(int32_t *)(base + (0x1e28c + SF3_PAL_MENU_DELTA_B)) = 0;
    TextSpriteInitialize(base + (0x3ba0 + SF3_PAL_MENU_DELTA_A), PAL_LABEL_COUNT);
    TextSpriteInitialize(base + (0x3e80 + PAL_ENTRY_SHIFT), PAL_ENTRY_COUNT);
    TextSpriteInitialize(base + (0x5820 + PAL_INSTRUCTION_SHIFT), PAL_INSTRUCTION_COUNT);
    TextActivateAllWindows(0);
    mMenuWindowB0 = TextAddWindow(-140, -91, 165, 168);
    mMainMenuWindow = TextAddWindow(PAL_MENU_X, 12, PAL_MENU_WIDTH, 100);
    mMenuWindowBC = TextAddWindow(44, -80, 109, 70);
    mMenuWindowB8 = TextAddWindow(-140, 80, 165, 10);
    TextSetWindowColor(mMenuWindowB0, 110, 130, 200);
    TextSetWindowColor(mMenuWindowBC, 110, 130, 200);
    TextSetWindowColor(mMainMenuWindow, 110, 130, 200);
    TextSetWindowJustification(mMainMenuWindow, 0);
    TextSetWindowMini(mMenuWindowBC, 1);
    TextSetWindowJustification(mMenuWindowB8, 0);
    lines = base + (0x69d0 + SF3_PAL_MENU_DELTA_B);
    for (row = 0, top = 10, bottom = 21; row < 5; top += 16, row++, bottom += 16) {
        for (i = 0; i < 4; i++) {
            xy0 = ((i & 2) ? PAL_MENU_X + PAL_MENU_WIDTH : PAL_MENU_X) | (((i & 2) ? bottom : top) << 16);
            xy1 = ((i & 1) ? PAL_MENU_X + PAL_MENU_WIDTH : PAL_MENU_X) | ((!(i & 1) ? bottom : top) << 16);
            EGSDisplayBuildLineF(lines + (i + row * 4) * 24, 0x00c8826e, xy0, xy1);
        }
    }
    DrawSync(0);
    StoreImage(D_80146988, base + (0x1e2b0 + SF3_PAL_MENU_DELTA_B));
    plasma = (SfMenuPlasma *)(base + (0x1e6b0 + SF3_PAL_MENU_DELTA_B));
    PlasmaInitPalette(4, D_80146978);
    PlasmaInit(plasma, 16, 64, 26);
    plasma->b4 = 8;
    plasma->b6 = 4;
    plasma->b5 = 32;
    plasma->b7 = 32;
    plasma->mode |= 2;
    plasma->speed = 4075;
    sprite = base + (0x6c10 + SF3_PAL_MENU_DELTA_B);
    MenuPlasmaCallee_800C5168(plasma, sprite, 1, 1);
    *(uint32_t *)(sprite + 12) = 0x2c604040;
    sprite[15] |= 2;
    ((SfMenuSpriteView *)sprite)->h4 = 2;
    *(uint16_t *)(sprite + 6) = 1;
    EGSDisplayAddPoly(MenuGlobal_80122720, sprite);
}

/* SF3 unit: menu2_i_menu_generic_start | iMenuGenericStart */
/* PAL member of src/recovered/menu2_update.c; original US notes below. */
#include "sf3/recovered.h"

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
    struct SF2Font16 *font = (struct SF2Font16 *)(MenuGlobal_80117688 + (0x3E80 + PAL_ENTRY_SHIFT));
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

/* SF3 unit: menu2_i_menu_move_cursor | iMenuMoveCursor */
/* PAL member of src/recovered/menu2_function_06990.c; original US notes below. */
#include "sf3/recovered.h"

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
    *(uint32_t *)(base + (0x6c20 + SF3_PAL_MENU_DELTA_B)) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + (0x6c30 + SF3_PAL_MENU_DELTA_B)) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + (0x6c28 + SF3_PAL_MENU_DELTA_B)) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + (0x6c38 + SF3_PAL_MENU_DELTA_B)) = (x2 & 0xffff) | (y2 << 16);
}

/* SF3 unit: menu2_i_menu_set_option | iMenuSetOption */
#include "sf3/menu_peer_names.h"
#include "sf3/menu2_names.h"
/* PAL member of src/recovered/menu2_i_menu_set_option.c; original US notes below. */
#include "sf2/recovered.h"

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

/* SF3 unit: menu2_i_remove_maps | iRemoveMaps */
/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU2.OVL +0x3424: iRemoveMaps (444 bytes). The assembler pads its .text to 448 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iRemoveMaps: SF3 port of SF2 src/recovered/overlay_sweep_round6.c (sf_func_80145268, SF2 MENU +0x3118, 444 bytes): waits for streaming if the map is still loading, deletes the two map sprites, the player marker and frame polygons and the quads of the eleven map markers, resets the five main-menu string intensities, clears the target rectangle and restores the plasma palette. The map markers are modelled as an array of 64-byte records (two 32-byte quads) in the menu work area; SF3 moves the block by +0xCD8 and has 11 markers. Testing the marker through (base->pq + i)->active and deleting &base->pq[i] reproduces retail's two address forms without any computed byte offsets. */
void iRemoveMaps(void)
{
    struct MenuSpr { uint8_t d[0x28]; int32_t active; };
    struct MenuPq { int32_t active; uint8_t d[0x1C]; uint8_t poly2[0x20]; }; /* one map marker: two 32-byte quads */
    struct MenuBlk {
        uint8_t p0[(0x6C40 + SF3_PAL_MENU_DELTA_B)];
        uint8_t polyA[0x18];
        uint8_t polyB[(0x1DC74 + SF3_PAL_MENU_DELTA_B) - (0x6C58 + SF3_PAL_MENU_DELTA_B)];
        struct MenuSpr spr[2];
        uint8_t p1[(0x1DF8C + SF3_PAL_MENU_DELTA_B) - (0x1DCCC + SF3_PAL_MENU_DELTA_B)];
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

/* SF3 unit: menu2_i_setup_centering | iSetupCentering */
/* PAL member of src/recovered/menu2_function_06268.c; original US notes below. */
#include "sf3/recovered.h"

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
    string = TextAddPersistentString(D_8014FBB4, *menu + (0x3E80 + PAL_ENTRY_SHIFT), 0, 0);
    TextSetStringJustification(string, 0);
    TextSetStringIntensity(string, 130, 160, 200);
    rect = TextStringRect(string, 0);
    base = *menu;
    poly = base + (0x1e290 + SF3_PAL_MENU_DELTA_B);
    EGSDisplayBuildPoly4F(poly, 0,
        ((rect[0] - 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] - 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16));
    base[(0x1e29f + SF3_PAL_MENU_DELTA_B)] |= 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, poly);
    MenuGlobal_8014F734 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80123666 |= 1;
}

/* SF3 unit: menu2_i_setup_weapon | iSetupWeapon */
/* PAL member of src/recovered/menu2_function_05500.c, adapted from SF2 overlay_sweep_round14.c (MIT). */
#include "sf2/recovered.h"

extern void iWeaponLoader(uint32_t index);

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
            sprite = MenuGlobal_80117688 + (0x1dccc + SF3_PAL_MENU_DELTA_B);
            D_8014F1F0 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014F1EC &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80117688 + (0x6c74 + SF3_PAL_MENU_DELTA_B)), 0xc000, 0, (SfAddress)iWeaponLoader);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_80146CCC, (SfAddress)(MenuGlobal_80117688 + (0x6c74 + SF3_PAL_MENU_DELTA_B)), 0xc000, -1, (SfAddress)iWeaponLoader))
            MenuGlobal_8014F1EC |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014FA60;
        mGenericMenuEntries[0].c = MenuSource_8014F6A8;
        D_8014F540 = 1;
    }
}

/* SF3 unit: menu2_initialize_option | iInitializeOption */
/* PAL builds: the same routine as src/recovered/menu2_initialize_option.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + (0x6C74 + SF3_PAL_MENU_DELTA_B));
        int32_t value = MenuCallee_8008CCB8(index++);
        MenuCallee_801438E0(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_801437B4(&MenuGlobal_8014ADA8, MenuCallee_8008CC64(), 0);
}

/* SF3 unit: menu2_leave_weapon | iLeaveWeapon */
/* PAL builds: the same routine as src/recovered/menu2_leave_weapon.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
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
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + (0x1DCCC + SF3_PAL_MENU_DELTA_B));
    first = MenuGlobal_8011F9C4;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_8001285C(first, entry);
        }
    }
}

/* SF3 unit: menu2_update | MenuExecute */
/* PAL builds: the same routine as src/recovered/menu2_update.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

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
        fade = (uint8_t *)(uintptr_t)(menuBase_80117688 + (0x1E6B0 + SF3_PAL_MENU_DELTA_B));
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


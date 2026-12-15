/* SF3 unit: menu2_i_flash_map_markers | iFlashMapMarkers */
/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU2.OVL +0x6660: iFlashMapMarkers (816 bytes); its .text is exactly the retail allocation. Written for SF3 from the retail disassembly (no SF1/SF2 source; SF2 MENU +0x68C0, 744 bytes, is the uncredited SF2 counterpart, shape 0.805). */
#include "sf2/recovered.h"

/* iFlashMapMarkers: map-screen marker flashing. A cosine of the system tick blends two colours (inline helper; the colours are passed by value and read byte-wise). With no current marker the player marker quad flashes; otherwise the player marker flashes and, unless the current marker is the special 0x1509C00 position or its objective check fails, the current marker quad flashes and is re-placed with InterfacePlaceQuad at the marker position packed in the map entry (x bits 8-17, y bits 18-25) with a 1-2-3-2 size cycle. The map markers are modelled as an array of 64-byte records (two 32-byte quads) after the player marker in the menu work area. */
#define MAP_X(b) ((int32_t)((b) << 14) >> 22)
#define MAP_Y(b) ((int32_t)((b) << 6) >> 24)

typedef struct MenuQuad { int32_t active; uint8_t d4[8]; uint32_t code; uint8_t d10[16]; } MenuQuad;
typedef struct MenuMarker { MenuQuad quad; MenuQuad pointer; } MenuMarker;
typedef struct MenuMapBlock {
    uint8_t unknown0[(0x1DF8C + SF3_PAL_MENU_DELTA_B)];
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

/* SF3 unit: menu2_i_menu_set_menu | iMenuSetMenu */
/* PAL menu-state layout. The original notes below describe the US source. */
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
    MenuGlobal_80114920[(0x1E6B0 + SF3_PAL_MENU_DELTA_B)] = 0x96;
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

/* SF3 unit: menu_peer_30c8 | MenuFunction_030C8 */
/* PAL builds: the same routine as src/recovered/menu_peer_30c8.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

extern SfAddress menuHeap_30C8;
extern void MenuCallee_30C8(void *slot);

void MenuFunction_030C8(void)
{
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_30C8 + (0x6C74 + SF3_PAL_MENU_DELTA_B));
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_30C8(slot);
}


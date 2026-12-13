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

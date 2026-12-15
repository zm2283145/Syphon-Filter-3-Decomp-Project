/* PAL menu-state layout. The original notes below describe the US source. */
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

    char buf[PAL_MAP_CAPACITY];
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
    win = base + (0x6c40 + SF3_PAL_MENU_DELTA_B);
    font = base + (0x3e80 + PAL_ENTRY_SHIFT);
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
            if (strlen(name) + strlen(prefix) + 3 >= PAL_MAP_CAPACITY)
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

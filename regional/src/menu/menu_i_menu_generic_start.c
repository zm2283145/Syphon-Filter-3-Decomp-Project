/* PAL menu-state layout. The original notes below describe the US source. */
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
    struct SF2Font16 *font = (struct SF2Font16 *)(MenuGlobal_80117688 + (0x3E80 + SF3_PAL_MENU_DELTA_A));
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

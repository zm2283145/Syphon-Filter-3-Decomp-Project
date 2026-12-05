/* SF3 retail BIN/TITLE2.OVL +0x2A58: iQuery, the query-window setup, a
 * 432-byte .text. Name from the SF2 title overlay manifest and the existing
 * TITLE2 rows that link it at 0x801533A8; no SF1/SF2 source, written from
 * the retail disassembly. */
#include "sf2/recovered.h"

extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern uint8_t *mData;
extern int32_t D_8015CC08;
extern int32_t D_8015CC18;
extern uint8_t *D_8015CC1C;
extern int32_t mQueryType;
extern void (*mQueryCallback)(int32_t choice);
extern uint32_t D_80150E38[];
extern uint8_t D_8015E72C[];
extern void iTitlePushMode(int32_t mode);
extern void iRemoveWindows(void);

void iQuery(int32_t query, int32_t type, int32_t unused,
                          void (*callback)(int32_t choice))
{
    int32_t mode = mTitleMode;
    SfAddress bits = (SfAddress)(uintptr_t)D_80150E38;
    int32_t bit = mode;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    int32_t window;

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    if (!(((const uint32_t *)(uintptr_t)bits)[word_index] & mask))
        return;
    if (mode != 1) {
        iTitlePushMode(1);
    } else {
        if (query == D_8015CC08)
            return;
        iRemoveWindows();
        mNewMenu = mode;
    }
    InterfaceSetMode(0, 10);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mQueryCallback = callback;
    D_8015CC08 = query;
    mQueryType = type;
    *(int32_t *)(mData + 0x8004) = window;
    switch ((uint32_t)type) {
    case 0:
        break;
    case 1:
        D_8015CC18 = 0;
        D_8015CC1C = D_8015E72C;
        break;
    case 4:
        D_8015CC18 = 0;
        D_8015CC1C = 0;
        break;
    case 2:
        D_8015CC18 = 1;
        D_8015CC1C = 0;
        break;
    }
}
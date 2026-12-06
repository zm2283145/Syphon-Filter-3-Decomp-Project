/* SF3 retail BIN/TITLE.OVL +0x59D8..+0x5B64: TitleFunction_059D8 (396 bytes); the assembler pads its .text to 400 (4 unowned alignment bytes, flagged on the row). */
#include "sf3/recovered.h"

/* TitleFunction_059D8: rebuilds the current title menu. */
void TitleFunction_059D8(int32_t which)
{
    struct TitleMode {
        SfAddress entries;
        int32_t count;
        int32_t f08;
        void (*select)(int32_t item);
        void (*leave)(void);
        void (*enter)(void);
        int32_t f18;
        int32_t f1C;
    };
    extern struct TitleMode mModes[];
    extern int32_t mTitleMode;
    extern int32_t mNewMenu;
    extern int32_t mCurItem;
    extern uint8_t *mData;
    extern void iSetSelection(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern void TitleFunction_056AC(int32_t a, SfAddress entries, int32_t count);
    extern void TitleFunction_00D10(void);
    struct TitleMode *m;
    int32_t i;

    for (i = 0; i < 7; i++) {
        if ((which >> i) & 1) {
            which = i;
            mNewMenu &= ~(1 << i);
            break;
        }
    }
    m = &mModes[mTitleMode];
    iSetSelection(0, 0, 0, 0, 0);
    iSetSelection(1, 0, 0, 0, 0);
    for (i = 0; i < 30; i++)
        ((int32_t *)(mData + 0x8020))[i] = -1;
    if (m->leave)
        m->leave();
    if (((int32_t *)(mData + 0x8004))[which] != -1 && m->count)
        TitleFunction_056AC(((int32_t *)(mData + 0x8004))[which], m->entries, m->count);
    if (m->enter)
        m->enter();
    if (m->select)
        m->select(mCurItem);
    TitleFunction_00D10();
}

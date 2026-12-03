/* SF3 retail BIN/TITLE2.OVL +0x74CC. Name is a guess: resets both title cursors and, when
 * the save area flag is clear, releases its six 44-byte entries. */
#include "sf2/recovered.h"

extern int32_t mCursors[4];
extern uint8_t *mData;
extern int32_t title2Pool_80122720;
extern void iKillCursor(int32_t cursor);
extern void Title2Native_800128E4(int32_t pool, uint8_t *entry);

void Title2ResetCursors_74CC(void)
{
    int32_t i;
    int32_t *cursor;
    iKillCursor(0);
    iKillCursor(1);
    InterfaceForceOff(0, 0);
    cursor = mCursors;
    mCursors[1] = 0;
    *cursor = 0;
    mCursors[3] = 0;
    mCursors[2] = 0;
    *(int16_t *)cursor = 1;
    *(int16_t *)&mCursors[2] = 1;
    if (*(int32_t *)(mData + 0x9C00) == 0) {
        for (i = 0; i < 6; i++) {
            Title2Native_800128E4(title2Pool_80122720, mData + 0x9BD8 + i * 44);
        }
    }
}


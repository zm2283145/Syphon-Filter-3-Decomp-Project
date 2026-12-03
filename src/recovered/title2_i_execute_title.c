/* SF3 retail BIN/TITLE2.OVL +0x45AC: counterpart of SF2 SYPHON.MAP iExecuteTitle (same
 * slot between iStartFirstLevel and iExecuteQuery). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t mCurItem;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern void iTitlePushMode(int32_t mode);
extern void Title2Native_800A86B4(uint8_t *text, int32_t id);
extern void iOperationPush(int32_t operation);
extern void Title2Callee_35C4(int32_t value);
extern void Title2Native_80062D10(int32_t a, int32_t b);

void iExecuteTitle(void)
{
    if (*(int32_t *)(mData + 0x9A7C) != 6) {
        SysPlaySong(5, 1, 0, 0);
        switch (mCurItem) {
        case 0:
            iTitlePushMode(10);
            break;
        case 1: {
            int32_t window;
            Title2Native_800A86B4(mData + 0x8098, 410);
            window = TextAddWindow(-114, -38, 220, 99);
            TextSetWindowColor(window, 110, 130, 200);
            TextSetWindowJustification(window, 0);
            *(int32_t *)(mData + 0x8004) = window;
            iOperationPush(6);
            Title2Callee_35C4(1);
            iTitlePushMode(5);
            Title2Native_80062D10(0, 10);
            break;
        }
        }
    }
}

/* SF3 retail BIN/TITLE2.OVL +0x3518. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t titleSelectedLevel;
extern int32_t title2Word_8015CCC8;
extern void *title2QueryText_8015E91C;
extern uint8_t Title2Native_800B0B88(uint8_t *save);
extern int32_t Title2Native_800B0BE0(uint8_t *save);
extern void iTitlePushMode(int32_t mode);
extern void iTitlePopMode(void);
extern void iTitleRestart(void);
extern void iQuery(void *text, int32_t a, int32_t b, void (*callback)(void));

void Title2ContinueSave_3518(void)
{
    if (Title2Native_800B0B88(mData + 4)) {
        int32_t level = Title2Native_800B0BE0(mData + 4);
        titleSelectedLevel = level;
        title2Word_8015CCC8 = 1;
        if (level < 19) {
            iTitlePushMode(11);
        } else {
            InterfaceForceOff(0, 0);
            iTitlePopMode();
            iTitlePushMode(9);
        }
    } else {
        iQuery(title2QueryText_8015E91C, 1, 0, iTitleRestart);
    }
}


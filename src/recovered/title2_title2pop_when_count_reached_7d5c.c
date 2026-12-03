/* SF3 retail BIN/TITLE2.OVL +0x7D5C. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern void iTitlePopMode(void);

void Title2PopWhenCountReached_7D5C(void)
{
    if (!(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52))) {
        iTitlePopMode();
    }
}

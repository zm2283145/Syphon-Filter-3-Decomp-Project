/* SF3 retail BIN/TITLE2.OVL +0x7DB4. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2Word_8015C790;
extern int32_t title2Word_8015C798;
extern void Title2Callee_B654(int32_t player, int32_t value);
extern void Title2Callee_B6E4(int32_t player, int32_t value);
extern void MenuCallee_800A6BA0(void);
extern void Title2Native_80026E94(uint8_t *data);

void Title2LeaveMp_7DB4(void)
{
    Title2Callee_B654(0, 10);
    Title2Callee_B6E4(0, 27);
    Title2Callee_B6E4(1, 27);
    MenuCallee_800A6BA0();
    title2Word_8015C790 = 0;
    title2Word_8015C798 = 0;
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x17CE8) = 4075;
    Title2Native_80026E94(mData + 0x18CEC);
}

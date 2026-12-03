/* SF3 retail BIN/TITLE2.OVL +0x2760. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2Pool_80122720;
extern uint8_t title2Entries_8015E2D8[];
extern void Title2Native_801482B0(void);
extern void Title2Native_800129C8(int32_t pool, uint8_t *entry);
extern void Title2Native_80026E94(uint8_t *data);
extern void Title2Callee_1F7C(void);
extern void Title2Native_80015D50(void);

void Title2Shutdown_2760(void)
{
    Title2Native_801482B0();
    Title2Native_800129C8(title2Pool_80122720, title2Entries_8015E2D8);
    Title2Native_800129C8(title2Pool_80122720, title2Entries_8015E2D8 + 32);
    Title2Native_80026E94(mData + 0x18CEC);
    InterfaceForceOff(0, 1);
    Title2Callee_1F7C();
    Title2Native_80015D50();
}


/* SF3 retail BIN/TITLE2.OVL +0x7860. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t mTitleMode;
extern int32_t title2Word_80121BC0;
extern void Title2Callee_2760(void);

void Title2EnterMode17_7860(void)
{
    Title2Callee_2760();
    mTitleMode = 17;
    title2Word_80121BC0 = 0;
}

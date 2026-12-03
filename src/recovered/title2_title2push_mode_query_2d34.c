/* SF3 retail BIN/TITLE2.OVL +0x2D34. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void *title2QueryText_8015E8E8;
extern void iTitlePushMode(int32_t mode);
extern int32_t Title2Check_2C08(void);
extern void Title2QueryCallback_27E0(void);
extern void iQuery(void *text, int32_t a, int32_t b, void (*callback)(void));

void Title2PushModeQuery_2D34(void)
{
    iTitlePushMode(5);
    if (Title2Check_2C08()) {
        iQuery(title2QueryText_8015E8E8, 1, 1, Title2QueryCallback_27E0);
    }
}

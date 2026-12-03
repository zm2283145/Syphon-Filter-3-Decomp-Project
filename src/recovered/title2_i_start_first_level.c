/* SF3 retail BIN/TITLE2.OVL +0x4580: counterpart of SF2 SYPHON.MAP iStartFirstLevel
 * (same slot after iSetTextRect); the SF3 body has no argument test. */
#include "sf2/recovered.h"

extern void iTitlePushMode(int32_t mode);

void iStartFirstLevel(void)
{
    InterfaceForceOff(0, 0);
    iTitlePushMode(11);
}

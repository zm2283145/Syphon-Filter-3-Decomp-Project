#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_syscas_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void SYSCasInit(void)
{
    extern int mCASRtBuf[];
    extern int mCASGobjList;
    extern short mCASDelayGobjID;
    extern int mCASDelayTime;
    extern int mCASDelayStartTime;
    mCASRtBuf[1] = 0;
    mCASGobjList = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
}

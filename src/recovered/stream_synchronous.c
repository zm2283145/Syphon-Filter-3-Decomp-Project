#include "sf3/recovered.h"

/* Adapted from the SF2 repository source (src/recovered/streaming_control.c); name from the SF2 SYPHON.MAP.
 * SF3 adds the XA stop (when not paused) and UnpauseTerrainStream before the SF2 wait loop.
 * gSystemState is declared unsized so it keeps absolute (lui) addressing. */
extern int32_t gSystemState[];
extern SfAddress gStreamReqListRun, gStreamReqListPause;
void SysStopXA(void);
void UnpauseTerrainStream(void);

void StreamSynchronous(void)
{
    extern int32_t gSystemStateFirst[] __asm__("gSystemState+0");

    if (gSystemStateFirst[0] == 0) {
        SysStopXA();
    }
    UnpauseTerrainStream();
    while (gSystemState[0] == 0 ? gStreamReqListRun : gStreamReqListPause) {
        CheckStreamRequests(0);
        CheckStreamRequests(0);
    }
}
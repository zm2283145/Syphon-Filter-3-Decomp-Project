#include "sf3/recovered.h"

/* gRestartFlag and gTrackBase are SF2 prototype SYPHON.MAP counterpart names.
 * gPlayerInfoFar aliases gPlayerInfo (absolute addressing). */
extern uint8_t gRestartFlag;
extern int32_t gTrackBase;
extern SfAddress gPlayerInfoFar[];

void InitScenery(void)
{
    int32_t track = *(int32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfoFar[0] + 8u) + 0xcu) + 0x14u);

    gRestartFlag = 1;
    gTrackBase = track + 1000;
}

#include "sf3/recovered.h"

/* Names are SF2 prototype SYPHON.MAP names. Requests are one word each;
 * the element type is an authored view. */
extern int16_t gMoveRequestCount;
extern int16_t gPrevMoveRequestCount;
extern uint32_t gMoveRequests[];
extern uint32_t gPrevMoveRequests[];

void GameSysClearMoveRequests(void)
{
    int16_t i;
    for (i = 0; i < gMoveRequestCount; i++)
        gPrevMoveRequests[i] = gMoveRequests[i];
    gPrevMoveRequestCount = gMoveRequestCount;
    gMoveRequestCount = 0;
}
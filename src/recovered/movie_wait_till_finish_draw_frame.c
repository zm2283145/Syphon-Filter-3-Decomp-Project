#include "sf3/recovered.h"

/* MovieWaitTillFinishDrawFrame: SF2 prototype SYPHON.MAP name by position and size (128 bytes, directly before
 * MoviePause in both). Decompiled for SF3 retail MOVIE +0x129C (bulk sweep near-miss refinement). Returns 28 when no
 * movie is open; otherwise spins a bounded busy-wait for the end-of-frame flag and then forces it set. */

extern uint8_t movieOpenFlag;
extern uint8_t gEndOfFrameFlag;

int32_t MovieWaitTillFinishDrawFrame(void)
{
    uint32_t count = 0;
    uint32_t limit;
    int32_t done;

    if (movieOpenFlag == 0)
        return 28;
    if (gEndOfFrameFlag == 0) {
        limit = 1000000;
        done = 0;
        while (!done) {
            if (count++ > limit)
                break;
        }
        if (gEndOfFrameFlag == 0)
            gEndOfFrameFlag = 1;
    }
    return 0;
}

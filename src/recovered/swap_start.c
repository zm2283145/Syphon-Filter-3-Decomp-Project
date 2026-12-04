#include "sf3/recovered.h"

/* SwapStart: SYPHON.MAP name by position (between SwapExec and CheckStreamRequests); SF3 body checks the CD shell instead of opening SF2's text window. */

/* SwapStart: SYPHON.MAP name by position (between SwapExec and CheckStreamRequests; SysStatePush reference kept).
 * SF3 rewrote the body: instead of SF2's text window it asks the CD drive (CdSync / CdlNop status) whether the
 * shell was opened and compares the requested disc with the current one. mSwapState is the SF2 MAP name of the gp
 * flag byte; gCurrentDisc (0x80122358) is the SF2 MAP name (iSndRegisterXA references it too); sf3_stream_cd_result is the existing SF3 name. */
typedef struct SfSwapState {
    uint8_t disc : 1;
    uint8_t busy : 1;
    uint8_t started : 1;
    uint8_t opened : 1;
} SfSwapState;

extern SfSwapState mSwapState;
extern int8_t gCurrentDisc;

int32_t SwapStart(int32_t disc, int32_t push)
{
    SfCdLocation param;
    int32_t changed = 0;
    int32_t opened = 0;

    param.byte[0] = 0;
    if (CdSync(0, 0) == 5) {
        changed = 1;
        opened = 1;
    }
    CdControl(1, &param, sf3_stream_cd_result);
    if (sf3_stream_cd_result[0] & 0x10) {
        changed = 1;
        opened = 1;
    }
    if (gCurrentDisc != disc) {
        changed = 1;
    }
    if (changed || push) {
        mSwapState.disc = disc;
        mSwapState.busy = 0;
        mSwapState.started = 1;
        if (opened) {
            gCurrentDisc = -1;
            mSwapState.opened = 1;
        } else {
            mSwapState.opened = 0;
        }
        if (push) {
            SysStatePush(13);
        }
    }
    return changed;
}
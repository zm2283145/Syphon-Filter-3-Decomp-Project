#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_casrequest_action.c; names from the SF2 SYPHON.MAP. */

void CASRequestAction(int id, int action)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern unsigned int mCASDelayTime;
    extern short mCASDelayGobjID;
    extern unsigned int mCASDelayStartTime;
    extern SfAddress mCASGobjList;
    uint8_t *gobj = (uint8_t *)(*gGobjArrayFar)[id];
    uint8_t *req = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 16);
    if (!action)
        return;
    if (mCASDelayTime && mCASDelayGobjID == *(short *)(gobj + 2)) {
        if (mCASDelayTime < gSystemTick[0] - mCASDelayStartTime) {
            mCASDelayTime = 0;
            mCASDelayStartTime = 0;
        }
        return;
    }
    if ((unsigned char)iCASRequest(req, action)) {
        if (!EGSListFind(&mCASGobjList, 0, (SfAddress)gobj))
            EGSListAdd(&mCASGobjList, (SfAddress)gobj);
    }
}



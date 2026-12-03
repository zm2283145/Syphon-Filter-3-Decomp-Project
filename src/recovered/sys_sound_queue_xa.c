#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E194); names from the SF2 SYPHON.MAP. */

void SysSoundQueueXA(int16_t id)
{
    extern uint8_t mSndCallbackInfo[];
    extern void iSndQueueXACB();
    *(int32_t *)(mSndCallbackInfo + 0x10) = -3;
    *(int16_t *)(mSndCallbackInfo + 0x14) = -1;
    *(int16_t *)(mSndCallbackInfo + 0x16) = -1;
    mSndCallbackInfo[0x1C] = 0xFF;
    *(int16_t *)(mSndCallbackInfo + 0x18) = id;
    mSndCallbackInfo[0x1D] = 0x50;
    EGSDisplayQueueInterrupt((SfAddress)iSndQueueXACB, 100, 0);
}

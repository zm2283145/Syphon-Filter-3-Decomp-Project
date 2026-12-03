#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E0A0); names from the SF2 SYPHON.MAP. */

void SysPauseXA(uint32_t value)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void iSndXACB();
    extern void SysStopXA();
    extern void snd_PauseXA(int32_t);
    SfSndCBInfo *cb = &mSndCallbackInfo[0];
    uint8_t mode = value;
    if (mode == 2) {
        if (cb->state == -5)
            SysStopXA();
    } else if (mode != 0) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            cb->state = -5;
            snd_PauseXA(1);
        }
    } else if (cb->state == -5) {
        cb->state = -6;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
}

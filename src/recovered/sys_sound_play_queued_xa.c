#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E22C); names from the SF2 SYPHON.MAP. */

int32_t SysSoundPlayQueuedXA(int32_t gobj_id, int32_t index)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern SfAddress *gGobjArray_far;
    extern void SysPlayXA(int32_t, SfAddress, int32_t, int32_t, int32_t);
    if (mSndCallbackInfo[1].state != -3) {
        if (gobj_id != -1)
            SysPostMessage((uint8_t)gobj_id, 4, 0xFFFF, index, 0, 0, 0, 0);
        mSndCallbackInfo[1].a = -1;
        mSndCallbackInfo[1].b = -1;
        mSndCallbackInfo[1].c = 0xFF;
        mSndCallbackInfo[1].d = 0x50;
        return 0;
    }
    mSndCallbackInfo[1].state = -4;
    mSndCallbackInfo[1].a = gobj_id;
    mSndCallbackInfo[1].c = 1;
    mSndCallbackInfo[1].d = 0x50;
    mSndCallbackInfo[1].b = index;
    SysPlayXA(mSndCallbackInfo[1].id, gGobjArray_far[index], 1, 0, 0x50);
    return 1;
}

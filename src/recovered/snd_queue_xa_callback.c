#include "sf3/recovered.h"

/* iSndQueueXACB: */

typedef struct SfSndCBInfo {
    int32_t state;
    int16_t a;
    int16_t b;
    int16_t id;
    int16_t pad;
    uint8_t c;
    uint8_t d;
    uint8_t pad2[2];
} SfSndCBInfo;

/* mSndCallbackInfo1 = mSndCallbackInfo[1] (SYPHON.MAP array, 16-byte records), the queued-XA record, declared as
 * its own 16-byte object so that -G16 keeps every access a separate lui/at address (no address CSE). */
extern SfSndCBInfo mSndCallbackInfo1;

void iSndQueueXACB(void)
{
    if (mSndCallbackInfo1.id != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (mSndCallbackInfo1.id & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    mSndCallbackInfo1.id = -1;
    mSndCallbackInfo1.a = -1;
    mSndCallbackInfo1.b = -1;
    mSndCallbackInfo1.c = 0xFF;
    mSndCallbackInfo1.state = -1;
    mSndCallbackInfo1.d = 0x50;
}



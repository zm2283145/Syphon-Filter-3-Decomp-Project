#include "sf3/recovered.h"

/* iSndQueueXACB: SYPHON.MAP name by position (SF2 prototype 0x80089434, between iSndXACB and SysPlayXA). Drops the queued XA request: posts the end-of-stream message for its id (if any) and resets the queued record mSndCallbackInfo[1] (state/ids -1, volume byte 0xFF, 0x50). Built with -G16 (compiler_extra_flags) so the 16-byte record view keeps per-store lui addressing like retail. */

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



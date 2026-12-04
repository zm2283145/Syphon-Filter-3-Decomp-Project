#include "sf3/recovered.h"

/* iSndXACB: SYPHON.MAP name by position (SF2 prototype 0x80089260, between SysXASetFrameCB and iSndQueueXACB; it re-queues itself via EGSDisplayQueueInterrupt). Display-interrupt XA monitor: while the current XA (mSndCallbackInfo[0]) plays it tracks the stream position, updates the XA volume/pan from the speaking gobj (iSndCalcVolPan, subtitle when quiet) and re-arms; when the stream ends or stalls for 61 ticks it stops it, posts the end messages and resets the record; resumes a paused stream (-6) and starts a queued one (mSndCallbackInfo[2], -2) via SysPlayXA. */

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

extern SfSndCBInfo mSndCallbackInfo[];
extern SfAddress gGobjArray_far[] __asm__("gGobjArray");
/* mXALastPos / mXAStallTicks: authored names (no SYPHON.MAP counterpart) for the last XA sector position and the
 * number of callbacks it has not moved (61+ = stalled stream, stopped). */
extern uint32_t mXALastPos;
extern uint32_t mXAStallTicks;
extern uint8_t sf3_terrain_stream_pause_far[] __asm__("sf3_terrain_stream_pause");
extern void snd_StopXA(void);
extern void snd_ContinueXA(void);
extern void snd_SetXAVolPan(int32_t vol, int32_t pan);
extern void SysFlushXAId(int32_t id) __asm__("SysFlushXA");
extern void iSndCalcVolPan(int32_t a, int32_t b, void *gobj, int32_t d, int16_t *vol, int16_t *pan);
extern void iScriptEventSubtitle(int32_t id);
extern void SysPlayXA(int32_t id, void *gobj, int32_t a, int32_t b, int32_t c);

void iSndXACB(void)
{
    SfSndCBInfo *cb = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;

    if (cb->state == -1 && mSndCallbackInfo[0].id != -1) {
        uint32_t pos = snd_GetXAPos();

        if (pos != mXALastPos) {
            mXAStallTicks = 0;
            mXALastPos = pos;
        } else {
            mXAStallTicks++;
        }
        if (!snd_PlayingXA() || mXAStallTicks > 60) {
            if (snd_PlayingXA() && mXAStallTicks > 60)
                snd_StopXA();
            if (cb->a != -1 && cb->b != -1)
                SysPostMessage((uint8_t)cb->a, 4, 0xFFFF, cb->b, 0, 0, 0, 0);
            SysFlushXAId(cb->id);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (cb->id & 0xFFFF) | 0x50000, 0, 0, 0);
            cb->a = -1;
            cb->b = -1;
            cb->id = -1;
            cb->c = 0xFF;
            cb->d = 0x50;
        } else {
            if (cb->b != -1 && cb->id != -1) {
                iSndCalcVolPan(4, -1, (void *)((SfAddress *)gGobjArray_far[0])[cb->b], 0, &vol, &pan);
                snd_SetXAVolPan(vol, pan);
                if (vol < 20)
                    iScriptEventSubtitle(cb->id);
            }
            cb->state = -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
        }
    }
    if (cb->state == -6) {
        sf3_terrain_stream_pause_far[0] = 1;
        snd_ContinueXA();
        cb->state = -1;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
    if (mSndCallbackInfo[2].state == -2) {
        void *gobj = 0;

        if (mSndCallbackInfo[2].b != -1)
            gobj = (void *)((SfAddress *)gGobjArray_far[0])[mSndCallbackInfo[2].b];
        SysPlayXA(mSndCallbackInfo[2].id, gobj, 1, 0, 80);
    }
}



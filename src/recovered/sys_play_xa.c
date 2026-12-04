#include "sf3/recovered.h"

/* SysPlayXA: SYPHON.MAP name by position (SF2 prototype 0x800894C4, between iSndQueueXACB and SysStopXA). Starts an XA line for a gobj: refuses while the player (or a dead NPC speaker) is down; when the stream can be taken (StreamLock, or priority 1 over a non-priority line) it stops the current XA, computes volume/pan, plays it from mXAScenes (mXATrash in multiplayer), fills mSndCallbackInfo[0], starts subtitles and pulls in a pending owner (-4) or drops a queued line (-2); otherwise it queues the line in mSndCallbackInfo[2] (or, in system state 7, stops XA and posts the end message). Re-arms iSndXACB. */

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
extern uint32_t mXALastPos;
extern uint32_t mXAStallTicks;
extern int32_t mXAScenes;
extern int32_t mXATrash;
extern int32_t gSystemState;
extern void CdReadyCallback(int32_t cb);
extern int32_t snd_PlayXAStream(int32_t file, int32_t id, int32_t vol, int32_t pan, int32_t a, int32_t b, int32_t c, int32_t d);
extern void SubtitleXAStart(int32_t id);
extern void SysStopXA(void);
extern void iSndXACB(void);
extern void iSndCalcVolPan(int32_t a, int32_t b, void *gobj, int32_t d, int16_t *vol, int16_t *pan);

void SysPlayXA(int32_t id, uint8_t *gobj, int32_t priority, int32_t unused, int32_t volume)
{
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t *gPlayerInfo[];
    extern int32_t gSystemState_far[] __asm__("gSystemState");
    SfSndCBInfo *cb = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;

    if (!gMultiPlayerFlag_far[0] && *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 24) + 8) <= 0)
        return;
    if (gPlayerInfo[0] == 0)
        return;
    if (gobj != 0 && gobj[38] == 2 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0
        && *(int32_t *)(*(uint8_t **)(gobj + 28) + 4) >= 0)
        return;
    if ((uint8_t)StreamLock() || (snd_PlayingXA() && cb->c != 1 && priority == 1)) {
        int32_t file;

        if (snd_PlayingXA())
            SysStopXA();
        cb->d = volume;
        iSndCalcVolPan(4, -1, gobj, 0, &vol, &pan);
        if (gMultiPlayerFlag_far[0])
            file = mXATrash;
        else
            file = mXAScenes;
        if (file == 0)
            return;
        CdReadyCallback(0);
        if (snd_PlayXAStream(file, id, vol, pan, 2, 1, 0, 100) != 0)
            return;
        cb->state = -1;
        cb->id = id;
        cb->a = -1;
        cb->c = priority;
        cb->d = volume;
        mXALastPos = snd_GetXAPos();
        mXAStallTicks = 0;
        if (vol >= 21)
            SubtitleXAStart(id);
        if (gobj != 0)
            cb->b = *(int16_t *)(gobj + 2);
        else
            cb->b = -1;
        if (mSndCallbackInfo[1].state == -4) {
            int16_t a;
            int16_t b;

            mSndCallbackInfo[1].state = -1;
            a = mSndCallbackInfo[1].a;
            b = mSndCallbackInfo[1].b;
            mSndCallbackInfo[1].id = -1;
            mSndCallbackInfo[1].a = -1;
            mSndCallbackInfo[1].b = -1;
            mSndCallbackInfo[1].c = 0xFF;
            mSndCallbackInfo[1].d = 0x50;
            cb->a = a;
            cb->b = b;
        }
        if (mSndCallbackInfo[2].state == -2) {
            mSndCallbackInfo[2].state = -1;
            mSndCallbackInfo[2].id = -1;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].b = -1;
            mSndCallbackInfo[2].c = 0xFF;
            mSndCallbackInfo[2].d = 0x50;
        }
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
    } else {
        if (priority == 0)
            return;
        if (gSystemState_far[0] != 7) {
            mSndCallbackInfo[2].state = -2;
            mSndCallbackInfo[2].id = id;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].c = priority;
            mSndCallbackInfo[2].d = volume;
            mSndCallbackInfo[2].b = gobj != 0 ? *(int16_t *)(gobj + 2) : -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
        } else {
            SysStopXA();
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (id & 0xFFFF) | 0x50000, 0, 0, 0);
        }
    }
}



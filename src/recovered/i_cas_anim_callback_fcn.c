/* iCASAnimCallbackFcn: SYPHON.MAP name (SF2 0x80040B44, same 1128-byte body).
 * CAS animation event callback: clears the event bit on the display HA, dispatches the
 * per-sequence callback table (event 0x04xxxxxx selects the next entry, 0x80000000 ends),
 * promotes a matching pending track slot and queues the request copy at +0x68. */
#include <stdint.h>

typedef struct { int32_t gobj; int32_t anim; uint8_t b8; uint8_t b9; int16_t pad; int32_t c; int16_t *seq; } CasReq;
typedef struct {
    int32_t pad0;
    int32_t anim[3];
    int32_t status[3];
    int32_t x1C[3];
    uint8_t ids[3][2];
    int16_t pad2E;
    int32_t x30[3];
    uint8_t pad3C[0x28];
    int16_t count;
    int16_t pad66;
    /* +0x68: queued CasReq copies, 20 bytes each */
} CasTracks;
typedef struct { uint8_t pad[16]; uint8_t *state; } CasCtl;
typedef struct { int16_t h0; int16_t id; int32_t w4; void *model; int32_t wC; CasCtl *cas; } CasGobj;
typedef struct { uint8_t pad[0x20]; uint32_t flags; int32_t w24; int32_t mode; } CasHA;
typedef struct { int16_t h0; int16_t seq; } CasAnimData;
typedef struct { int32_t event; void (*fn)(int32_t, int32_t, int32_t); } CasCallback;
typedef struct { uint8_t pad[9]; int8_t b9; int8_t bA; int8_t bB; uint8_t padC[3]; uint8_t bF; int16_t h10; uint8_t b12; } CasSeq;

extern CasGobj **gGobjArray;
extern CasAnimData *gCASAnimDataList[];
extern CasCallback *gCASAnimCallbackList[];
extern CasHA *EGSDisplayGetHA(void *model, int32_t anim);
extern CasSeq *CASGetAnimSequence(int16_t *seq, int32_t action, int32_t variant);
extern void iCASUpdateAnimData(CasGobj *gobj, int32_t old, int32_t new);
extern void CASRequestAction(int32_t id, int32_t action);

void iCASAnimCallbackFcn(int32_t unused, uint32_t event, CasReq *req)
{
    int32_t slot;
    CasGobj *gobj;
    CasHA *ha;
    CasAnimData *data;
    CasTracks *st;
    CasCallback *cbs;
    CasSeq *seq;
    uint8_t *q;
    int32_t n;
    int32_t sel;
    uint8_t found;
    int32_t i;

    gobj = gGobjArray[req->gobj];
    ha = EGSDisplayGetHA(gobj->model, req->anim);
    ha->flags &= ~event;
    slot = -1;
    data = gCASAnimDataList[req->anim];
    st = (CasTracks *)(gobj->cas->state + 8);
    if (data->seq != -1)
        cbs = gCASAnimCallbackList[data->seq];
    else
        cbs = 0;
    if (data != 0) {
        if (event == 0x80000000)
            iCASUpdateAnimData(gobj, req->anim, -1);
        if (cbs != 0) {
            n = 0;
            sel = -1;
            found = 0;
            for (; cbs[n].event != -1; n++) {
                if ((event & 0xFFFF0000) == 0x04000000 && (event & 0xFF) == cbs[n].event) {
                    found = 1;
                    if (cbs[n + 1].event != -1) {
                        sel = n + 1;
                    } else {
                        CasSeq *s = CASGetAnimSequence(req->seq, req->b9, req->c);
                        if ((ha->mode == 0x8000 && s->b9 == -1) || (ha->mode == 0x4000 && s->bA == -1)
                            || s->bB == -1)
                            sel = 0;
                    }
                    if (sel != -1)
                        ha->flags = ((ha->flags & ~0xFF) | 0x04000000) | cbs[sel].event;
                } else if ((event & 0xFFFF0000) == 0x80000000 && cbs[n].event == -1) {
                    found = 1;
                }
                if (found) {
                    cbs[n].fn(gobj->id, *req->seq, n);
                    break;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (st->anim[i] != 0xFF && st->anim[i] == req->anim) {
            slot = i;
            break;
        }
    }
    if (slot != -1 && st->status[slot] == 1 && event == 0x80000000) {
        st->status[slot] = 2;
        st->x1C[slot] = *req->seq;
        st->ids[slot][0] = req->b8;
        st->ids[slot][1] = req->b9;
        st->x30[slot] = req->c;
        CASRequestAction(gobj->id, 0x5B);
    }
    if (event == 0x80000000) {
        seq = CASGetAnimSequence(req->seq, req->b9, req->c);
        if (seq->bF != 0)
            CASRequestAction(gobj->id, seq->bF);
        if (seq->h10 != -1 || seq->b12 != 0) {
            q = (uint8_t *)st + st->count * 20;
            *(int32_t *)(q + 0x68) = req->gobj;
            q[0x70] = req->b8;
            q[0x71] = req->b9;
            *(int32_t *)(q + 0x74) = req->c;
            *(int16_t **)(q + 0x78) = req->seq;
            st->count++;
            CASRequestAction(gobj->id, 0x5B);
        }
    }
}

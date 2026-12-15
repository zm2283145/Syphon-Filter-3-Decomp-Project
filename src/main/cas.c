/* SF3 unit: sys_cas_init | SYSCasInit */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_syscas_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void SYSCasInit(void)
{
    extern int mCASRtBuf[];
    extern int mCASGobjList;
    extern short mCASDelayGobjID;
    extern int mCASDelayTime;
    extern int mCASDelayStartTime;
    mCASRtBuf[1] = 0;
    mCASGobjList = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
}

/* SF3 unit: bf_clear | BFClear */
#include <stdint.h>
#include <stddef.h>

/* Clears every bit of a bit field that is set in a mask (or the whole word
 * when no mask is given), walking down from the word holding bit `bits`.
 * Name from the SF2 prototype SYPHON.MAP. */
void BFClear(unsigned int *field, unsigned int *mask, int bits)
{
    unsigned int offset = (bits >> 5) * 4;
    unsigned int *p = (unsigned int *)(offset + (unsigned int)field);
    unsigned int *q = (unsigned int *)(offset + (unsigned int)mask);
    unsigned int *stop = field - 1;
    do {
        if (mask == NULL)
            *p = 0;
        else
            *p &= ~*q;
        p--;
        q--;
    } while (p != stop);
}
/* SF3 unit: bitfield_set | BFSet */
#include "sf3/recovered.h"

void BFSet(uint32_t *destination, const uint32_t *source, int32_t bit)
{
    int32_t word = bit >> 5;
    int32_t stop = -1;
    uint32_t *out = (uint32_t *)(uintptr_t)
                    ((uintptr_t)(word * 4) + (uintptr_t)destination);
    const uint32_t *in = (const uint32_t *)(uintptr_t)
                         ((uintptr_t)(word * 4) + (uintptr_t)source);
    do {
        *out |= *in;
        --in;
        --out;
        --word;
    } while (word != stop);
}

/* SF3 unit: bitfield_comp_eq | BFCompEQ */
#include "sf3/recovered.h"

uint32_t BFCompEQ(const uint32_t *left, const uint32_t *right, int32_t bit)
{
    int32_t word = bit >> 5;
    int32_t index = word;
    uint32_t count = 0;
    int32_t stop = -1;
    const uint32_t *right_end = (const uint32_t *)(uintptr_t)
                                ((uintptr_t)(word * 4) + (uintptr_t)right);
    const uint32_t *left_end = (const uint32_t *)(uintptr_t)
                               ((uintptr_t)(word * 4) + (uintptr_t)left);
    do {
        if ((*left_end & *right_end) == *right_end)
            ++count;
        --right_end;
        --index;
        --left_end;
    } while (index != stop);
    return count == (uint32_t)(word + 1);
}

/* SF3 unit: bitfield_comp_nz | BFCompNZ */
#include "sf3/recovered.h"

uint32_t BFCompNZ(const uint32_t *left, const uint32_t *right, int32_t bit)
{
    int32_t word = bit >> 5;
    uint32_t count = 0;
    int32_t stop = -1;
    const uint32_t *right_end = (const uint32_t *)(uintptr_t)
                                ((uintptr_t)(word * 4) + (uintptr_t)right);
    const uint32_t *left_end = (const uint32_t *)(uintptr_t)
                               ((uintptr_t)(word * 4) + (uintptr_t)left);
    do {
        if ((*left_end & *right_end) != 0)
            ++count;
        --right_end;
        --word;
        --left_end;
    } while (word != stop);
    return count & 0xffu;
}

/* SF3 unit: i_cas_anim_callback_fcn | iCASAnimCallbackFcn */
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

/* SF3 unit: cas_get_anim_sequence | CASGetAnimSequence */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_casget_anim_sequence.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

short *CASGetAnimSequence(short *object, int action, int variant)
{
    struct sequence { short action; short variant; char pad[16]; };
    extern struct sequence *gCASAnimSeqList[];
    short id = object[1];
    short count;
    int i;
    if (id == -1)
        return 0;
    count = ((unsigned char *)object)[9];
    for (i = 0; i < count; i++) {
        struct sequence *sequence = &gCASAnimSeqList[id][i];
        if (sequence->action < 0 || sequence->action == 0)
            return (short *)sequence;
        if (sequence->action == action) {
            if (sequence->variant == 0 || sequence->variant == variant)
                return (short *)sequence;
        }
    }
    return 0;
}


/* SF3 unit: i_cas_is_anim_valid | iCASIsAnimValid */
#include "sf3/recovered.h"

/* iCASIsAnimValid: SF2 SYPHON.MAP name by position and size (SF2 0x80041040, 172 bytes in both, directly after
 * CASGetAnimSequence and before iCASIsActionValid). Decompiled for SF3 from retail bytes (bulk sweep near-miss
 * refinement). Rejects a request while the current sequence entry is of kind 2; otherwise looks up the request's anim
 * sequence and rejects it only when both of its mask bytes (+4, +5) intersect the gobj's CAS action bits. */
int iCASIsAnimValid(uint8_t *gobj, uint8_t *act, uint8_t *req, int32_t mode)
{
    extern uint8_t *CASGetAnimSequence_u(uint8_t *act, uint8_t anim, int32_t mode) __asm__("CASGetAnimSequence");
    int32_t *list = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    uint8_t *seq;

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 0;
    seq = CASGetAnimSequence_u(act, req[1], mode);
    if (seq != 0) {
        if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[4]) {
            if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[5])
                return 0;
        }
    }
    return 1;
}

/* SF3 unit: i_cas_is_action_valid | iCASIsActionValid */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_casis_action_valid.c; names from the SF2 SYPHON.MAP. */

int iCASIsActionValid(uint8_t *cas, uint8_t *action, unsigned char *index)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })

    uint8_t *cur = *(uint8_t **)(*(uint8_t **)(cas + 16) + 16);
    int *list = (int *)(cur + 8);

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 1;
    if (*(int *)(action + 12) && !BIT_ARRAY_TEST(action + 12, *index))
        return 0;
    if ((unsigned char)BFCompEQ(*(const uint32_t **)(cas + 16), (const uint32_t *)(action + 16), 43) && !(unsigned char)BFCompNZ(*(const uint32_t **)(cas + 16), (const uint32_t *)(action + 24), 43))
        return 1;
    return 0;
}

/* SF3 unit: i_cas_update_action_data | iCASUpdateActionData */
#include "sf3/recovered.h"

/* iCASUpdateActionData: SF2 SYPHON.MAP name by position and size (SF2 0x800411E4, 632 bytes in both). Updates a gobj's CAS
 * action bit fields (gobj +16, 43 bits) for a request: when the current sequence entry is of kind 2, the anim sequence of
 * the request (CASGetAnimSequence) names up to three anim data records (bytes +6..+8, gCASAnimDataList) whose set/clear
 * masks (+8/+16) are applied; otherwise the action's own masks (+32/+40) are. A type-1 request also clears action bit
 * 20 unless bit 38 is set. */
void iCASUpdateActionData(uint8_t *gobj, uint8_t *act, uint8_t *req, int32_t mode)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] &= ~mask_; \
    })
    extern uint8_t *gCASAnimDataList[];
    extern uint8_t *CASGetAnimSequence_u(uint8_t *act, uint8_t anim, int32_t mode) __asm__("CASGetAnimSequence");
    extern void BFClear_u(uint32_t *destination, const uint32_t *source, int32_t bit) __asm__("BFClear");
    uint8_t updated = 0;
    int32_t *list = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);

    if (list[0] != -1 && list[list[0] + 4] == 2) {
        uint8_t *seq = CASGetAnimSequence_u(act, req[1], mode);
        if (seq != 0) {
            uint8_t *p;
            if (seq[6] != 255 && (p = gCASAnimDataList[seq[6]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 8), 43);
                updated = 1;
                BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 16), 43);
            }
            if (seq[7] != 255 && (p = gCASAnimDataList[seq[7]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 8), 43);
                updated = 1;
                BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 16), 43);
            }
            if (seq[8] != 255 && (p = gCASAnimDataList[seq[8]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 8), 43);
                updated = 1;
                BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 16), 43);
            }
        }
    }
    if (!updated) {
        BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(act + 32), 43);
        BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(act + 40), 43);
    }
    if (req[0] == 1) {
        uint32_t *bits = *(uint32_t **)(gobj + 16);
        if (BIT_ARRAY_TEST(bits, 20) && !BIT_ARRAY_TEST(bits, 38))
            BIT_ARRAY_CLEAR(bits, 20);
    }
}

/* SF3 unit: i_cas_update_anim_data | iCASUpdateAnimData */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_casupdate_anim_data.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iCASUpdateAnimData(uint8_t *cas, int old, int new)
{
    extern uint8_t *gCASAnimDataList[];
    extern void BFClear(uint32_t *, const uint32_t *, int32_t);
    if (old != -1) {
        *(uint32_t *)(*(uint8_t **)(cas + 16) + 8) &= ~*(uint32_t *)(gCASAnimDataList[old] + 28);
        BFClear(*(uint32_t **)(cas + 16), (uint32_t *)(gCASAnimDataList[old] + 16), 43);
    }
    if (new != -1) {
        *(uint32_t *)(*(uint8_t **)(cas + 16) + 8) |= *(uint32_t *)(gCASAnimDataList[new] + 24);
        BFSet(*(uint32_t **)(cas + 16), (uint32_t *)(gCASAnimDataList[new] + 8), 43);
    }
}

/* SF3 unit: i_cas_get_anim_seq_state | iCASGetAnimSeqState */
#include "sf3/recovered.h"

/* Bit-array test (iBitArrayTest shape, bits pointer first). */
static inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
{
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}
/* iCASGetAnimSeqState: SF2 SYPHON.MAP name by position (332 bytes in both games). Picks the state of a CAS animation
 * sequence for a gobj: scans the sequence's entries (20 bytes each, gCASAnimSeqList[seq +2], count seq +9) whose
 * state bit (+2) is set in the gobj's state bits (+16), whose priority (+12) is not above the best so far, whose
 * owner (+0, >0) matches cas[1], and which are not the empty template; returns the best entry's state (0 if none). */
int32_t iCASGetAnimSeqState(uint8_t *gobj, uint8_t *seq, uint8_t *cas)
{
    extern uint8_t *gCASAnimSeqList[];
    uint32_t best = 255;
    int32_t state = -1;
    int32_t i;
    uint8_t *e;
    int32_t n = seq[9];

    for (i = 0; i < n; i++) {
        e = gCASAnimSeqList[*(int16_t *)(seq + 2)] + i * 20;
        if (!iBitArrayTestBits(*(uint32_t **)(gobj + 16), *(int16_t *)(e + 2)))
            continue;
        if (e[12] > best)
            continue;
        if (*(int16_t *)e >= 0 && *(int16_t *)e != 0 && *(int16_t *)e != cas[1])
            continue;
        if (*(uint16_t *)(e + 6) == 0xFFFF && e[8] == 255 && e[13] == 0 && *(uint16_t *)(e + 14) == 0
            && *(int16_t *)(e + 16) == -1 && e[18] == 0)
            continue;
        best = e[12];
        state = *(int16_t *)(e + 2);
    }
    return state != -1 ? state : 0;
}
/* SF3 unit: cas_init | CASInit */
#include "sf3/recovered.h"

/* CASInit: SF2 prototype SYPHON.MAP name. Allocates a game object's CAS state (flag bits + anim
 * data with room for numAnims animation pointers) and the shared CAS runtime buffer on first use.
 * Field names are guesses; mCASRtBuf is the SF2 map name of the shared buffer record. */
typedef struct {
    uint8_t state;
    uint8_t numAnims;
    uint8_t pad2[2];
    SfAddress anims;
    int32_t current;
    int32_t weight[3];
    int32_t time[3];
    uint8_t pad36[72];
    int16_t flags108;
    uint8_t pad110[62];
} CASData; /* 172 bytes */

typedef struct {
    uint8_t bits[12];
    uint8_t active;
    uint8_t visible;
    uint8_t pad14[2];
    CASData *data;
} CASState; /* 20 bytes */

typedef struct {
    uint8_t count;
    uint8_t size;
    uint8_t pad[2];
    SfAddress buffer;
} CASRtBuf;

extern CASRtBuf mCASRtBuf;
extern void BFClear(void *bits, int first, int count);

void CASInit(int id, SfAddress a1, SfAddress a2, int numAnims)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    CASState *cas = (CASState *)EGSMemMalloc(20);
    CASData *data = (CASData *)EGSMemMalloc(172);
    SfAddress *buffer;
    int i;

    data->anims = EGSMemMalloc(numAnims * 4);
    data->state = 0;
    data->numAnims = numAnims;
    data->current = -1;
    data->flags108 = 0;
    for (i = 0; i < 3; i++) {
        data->weight[i] = 255;
        data->time[i] = 0;
    }
    cas->active = 1;
    cas->visible = 1;
    cas->data = data;
    *(CASState **)(gobj + 16) = cas;
    BFClear(cas, 0, 43);
    *(int32_t *)(*(uint8_t **)(gobj + 16) + 8) = 0;
    {
        extern SfAddress mCASRtBuf_buffer[] __asm__("mCASRtBuf+4");
        buffer = mCASRtBuf_buffer;
    }
    if (*buffer == 0) {
        mCASRtBuf.count = 0;
        mCASRtBuf.size = 20;
        *buffer = EGSMemMalloc(172);
    }
}

/* SF3 unit: cas_reset | CASReset */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_casreset.c; names from the SF2 SYPHON.MAP. */

void CASReset(int id)
{
    extern void BFClear(int *, int, int);
    SfAddress gobj = gGobjArray[id];
    char *cas = *(char **)(gobj + 0x10);
    int *track = *(int **)(cas + 0x10);
    int i;
    track[2] = -1;
    *(short *)((char *)track + 0x6c) = 0;
    for (i = 0; i < 3; i++) {
        track[i + 3] = 255;
        track[i + 6] = 0;
    }
    cas[12] = 1;
    cas[13] = 2;
    BFClear(*(int **)(gobj + 0x10), 0, 43);
    *(int *)(*(char **)(gobj + 0x10) + 8) = 0;
}

/* SF3 unit: cas_get_hip_motion | CASGetHipMotion */
/* CASGetHipMotion: ported from SF2 src/recovered/sf2_sweep_round2.c (CASGetHipMotion, SF2 0x80042AB0, 524 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin and the existing SF3 linker label. */
#include "sf2/recovered.h"

/* SYPHON.MAP CASGetHipMotion: returns the hip-motion entry for a gobj's
 * current animation, lazily building the procedural fallback table when the
 * animation is the hip-motion source itself. */
uint8_t *CASGetHipMotion(int32_t index)
{
    extern uint8_t **sf_gobjs[] __asm__("gGobjArray");
    extern uint8_t D_8011F0EC;
    extern uint8_t D_8012C110[];
    extern int8_t sf_hip_rows[][4] __asm__("D_8012C110+4");
    uint8_t *gobj;
    uint8_t *ha;
    int32_t motion;
    uint8_t *hip;
    uint8_t *anim;
    uint8_t *display;
    int32_t i;
    int32_t angle;

    gobj = sf_gobjs[0][index];
    ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0x4000);
    if (ha == 0) {
        ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0);
        if (ha == 0) {
            return 0;
        }
    }
    motion = *(int32_t *)(ha + 0x14);
    hip = EGSDisplayHAGetHipMotionArray(ha);
    if (hip != 0) {
        display = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x10);
        if (*(int32_t *)(display + 0x28) & 0x02000000) {
            anim = *(uint8_t **)(display + 0x2C);
        } else {
            anim = *(uint8_t **)(*(uint8_t **)(display + 0x2C) + 0x188);
        }
        if (anim[0] == 0xEA) {
            anim += anim[1] + (anim[2] << 8);
        }
        if (*(uint8_t **)(ha + 0xC) == anim) {
            if (D_8011F0EC != 0) {
                for (i = 0; i < 14; i++) {
                    sf_hip_rows[i][0] = 0;
                    angle = ((i + 1) << 12) / 7;
                    sf_hip_rows[i][1] = 99 - rcos(angle) * 3 / 4096;
                    sf_hip_rows[i][2] = 24 - rcos(angle) / 1024;
                }
                D_8011F0EC = 0;
            }
            return D_8012C110 + motion * 4;
        }
        if (motion == 1 && *(int32_t *)(ha + 0x2C) == 0) {
            return hip + 4;
        }
        return hip + (motion * 4 - 4);
    }
    return 0;
}

/* SF3 unit: cas_request | iCASRequest */
#include "sf3/recovered.h"

uint32_t iCASRequest(uint8_t *queue, uint32_t request)
{
    uint32_t current = queue[0];
    uint32_t slot = (uint8_t)current;
    if (slot < queue[1]) {
        uint32_t next = current + 1;
        uint32_t base = *(uint32_t *)(queue + 4);
        queue[0] = (uint8_t)next;
        *(uint32_t *)(uintptr_t)(base + slot * 4) = request;
    }
    return 1;
}

/* SF3 unit: cas_request_action | CASRequestAction */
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



/* SF3 unit: cas_process_anim | iCASProcessAnim */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_cas_apply_action.c,
 * blob e6df901e6fe8b632bc30ad5633a0689197b8d4ec.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define CAS_REGISTER(reg) __asm__(reg)
#else
#define CAS_REGISTER(reg)
#endif

/* The SF2 port derives from SF1 sub_80029048 (3def13d5, demo_map_matches.c).
 * SF3 and SF2 both look up event data by animation action and handle both players. */
void iCASProcessAnim(uint8_t *rtArg, void *set, uint8_t *req, int32_t sub)
{
    typedef struct {
        uint8_t pad00[4];
        uint8_t needFlags2;
        uint8_t blockFlags2;
        uint8_t actions[3];
        int8_t frames[3];
        uint8_t pad0C;
        uint8_t active;
        uint8_t mode;
        uint8_t nextAction;
        int16_t onStart;
        uint8_t startMsg;
    } SfCsSeq;
    typedef struct {
        int32_t id;
        int32_t action;
        uint8_t req0;
        uint8_t mode;
        uint8_t pad0A[2];
        int32_t sub;
        void *set;
    } SfCsEvt;
    typedef struct {
        int32_t id;
        uint8_t pad04[4];
        uint8_t req0;
        uint8_t mode;
        uint8_t pad0A[2];
        int32_t sub;
        void *set;
    } SfCsDef;
    typedef struct {
        int32_t current;
        int32_t action[3];
        int32_t state[3];
        uint8_t pad1C[32];
        /* Native event slot 2 shares storage with the deferred-action queue. */
        union {
            SfCsEvt events[3];
            struct {
                SfCsEvt prefix[2];
                int16_t numDeferred;
                uint8_t pad66[2];
                SfCsDef deferred[0]; /* Variable tail in the game queue. */
            } pending;
        } records;
    } SfCsSlots;
    typedef struct {
        uint8_t pad00[8];
        SfCsSlots slots;
    } SfCsQueue;
    typedef struct {
        int16_t pad00, events;
        uint32_t doneEvent;
    } SfCsAction;
    typedef struct {
        uint8_t pad00[8];
        uint32_t flags2;
        uint8_t active;
        uint8_t mode;
        uint8_t pad0A[2];
        SfCsQueue *queue;
    } SfCsCas;
    typedef struct {
        uint8_t pad00[4];
        int16_t anim;
        uint8_t pad06[22];
        void (*handler)(int32_t, uint32_t, SfCsEvt *);
        uint32_t eventMask;
        SfCsEvt *handlerArg;
        uint8_t pad28[4];
        int32_t frame;
    } SfCsHa;
    typedef struct {
        void *first;
        uint8_t pad04[4];
        uint8_t flags;
        uint8_t pad09[3];
        void *frame;
    } SfCsAnim;
    typedef struct {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfCsAnim *anim;
        uint8_t pad0C[4];
        SfCsCas *cas;
    } SfCsRt;
    extern SfCsRt *gPlayerInfo, *sf_gPlayer2Info;
    extern SfCsAction *gCASAnimDataList[];
    extern uint8_t *casAnimEventList[];
    extern int16_t *CASGetAnimSequence(int16_t *, int, int);
    extern void CASRequestAction(int, int);
    extern int iCASIsAnimValid(uint8_t *, uint8_t *, uint8_t *, int32_t);
    extern void iCASUpdateAnimData(uint8_t *, int, int);
    extern uint8_t *EGSDisplayHAStart3(uint8_t *, int, int, int, int);
    extern void EGSFrameUpdateHierarchy(void *);
    extern void iCASAnimCallbackFcn(int32_t, uint32_t, SfCsEvt *);
#define rt ((SfCsRt *)rtArg)
    uint8_t r[2];
    int16_t idx;
    int16_t lower;
    SfCsAction *table;
    uint8_t keep;
    uint8_t started;
    SfCsQueue *queue;
    SfCsSlots *t;
    SfCsSeq *seq;
    SfCsHa *ha;
    int32_t layer;
    uint32_t mask;
    int16_t action;
    int32_t frame;
    int16_t upper;
    int32_t i;

    idx = 0;
    lower = 0xFF;
    queue = rt->cas->queue;
    frame = 0;
    r[0] = req[0];
    action = 0xFF;
    r[1] = req[1];
    upper = 0xFF;
    keep = 0;
    started = 0;
    seq = (SfCsSeq *)CASGetAnimSequence((int16_t *)set, req[1], sub);
    t = &queue->slots;
    if (!seq)
        return;
    if (seq->active != 0) {
        rt->cas->active = seq->active;
        rt->cas->mode = seq->mode;
    }
    if (*(uint16_t *)seq->actions == 0xFFFF && seq->actions[2] == 0xFF) {
        if (seq->nextAction != 0) {
            CASRequestAction(rt->id, seq->nextAction);
        }
        if (seq->onStart != -1 || seq->startMsg != 0) {
            i = queue->slots.records.pending.numDeferred;
            t->records.pending.deferred[i].id = rt->id;
            t->records.pending.deferred[i].req0 = r[0];
            t->records.pending.deferred[i].mode = r[1];
            t->records.pending.deferred[i].sub = sub;
            t->records.pending.deferred[i].set = set;
            queue->slots.records.pending.numDeferred++;
        }
    } else if ((uint8_t)iCASIsAnimValid((uint8_t *)rt, set, r, sub)
               && (rt->anim->first != 0 || rt == gPlayerInfo || rt == sf_gPlayer2Info)) {
        layer = 0;
        do {
            mask = 0;
            if (layer == 0) {
                idx = 0;
                action = seq->actions[2];
                frame = seq->frames[2];
            } else if (layer == 0x4000) {
                if (upper != 0xFF && upper != -666) {
                    action = upper;
                    keep = 1;
                } else {
                    action = seq->actions[1];
                    frame = seq->frames[1];
                }
                idx = 1;
            } else if (layer == 0x8000) {
                if (lower != 0xFF && lower != -666) {
                    action = lower;
                    keep = 1;
                } else {
                    action = seq->actions[0];
                    frame = seq->frames[0];
                }
                idx = 0;
            }
            table = gCASAnimDataList[action];
            if (((layer == 0 || layer == 0x8000) && (rt->cas->flags2 & seq->needFlags2))
                || (layer == 0x4000 && (rt->cas->flags2 & seq->blockFlags2))) {
                action = 0xFF;
            }
            if (action != 0xFF) {
                ha = (SfCsHa *)(uintptr_t)EGSDisplayGetHAWithType((const uint8_t *)rt->anim, layer);
                if (ha == 0 || ha->anim != action || frame == -2 || lower != 0xFF || upper != 0xFF
                    || frame == -3) {
                    if (frame == -3) {
                        frame = 0;
                    }
                    if (ha != 0) {
                        if (keep) {
                            frame = ha->frame;
                        }
                        EGSDisplayHAStop((uint8_t *)rt->anim, ha->anim);
                    }
                    if (frame != -2) {
                        EGSDisplayHAStart3((uint8_t *)rt->anim, action, frame, layer, 20);
                        started = 1;
                        if (layer == 0x8000 && lower == 0xFF) {
                            if (seq->actions[1] == 0xFF) {
                                ha = (SfCsHa *)(uintptr_t)EGSDisplayGetHAWithType((const uint8_t *)rt->anim, 0x4000);
                                if (ha != 0) {
                                    upper = ha->anim;
                                }
                            } else {
                                upper = -666;
                            }
                        } else if (layer == 0x4000 && upper == 0xFF) {
                            if (seq->actions[0] == 0xFF) {
                                ha = (SfCsHa *)(uintptr_t)EGSDisplayGetHAWithType((const uint8_t *)rt->anim, 0x8000);
                                if (ha != 0) {
                                    lower = ha->anim;
                                }
                            } else {
                                lower = -666;
                            }
                        }
                        if (table) {
                            iCASUpdateAnimData((uint8_t *)rt, -1, action);
                            if (table->doneEvent != 0) {
                                if (t->current == -1) {
                                    int32_t j;

                                    for (j = 0; j < 3; j++) {
                                        if (t->state[j] == 0) {
                                            t->current = j;
                                            break;
                                        }
                                    }
                                }
                                t->state[t->current] = 1;
                                t->action[t->current] = action;
                                {
                                    register uint32_t flags CAS_REGISTER("$3") = table->doneEvent;
                                    register uint32_t done CAS_REGISTER("$2") = 0;
                                    if (flags)
                                        done = (uint32_t)((flags & 4) != 0) << 31;
                                    mask |= done;
                                }
                            }
                            if (table->events != -1) {
                                mask |= 0x04000000 | casAnimEventList[table->events][0];
                            }
                        }
                        mask |= 0x80000000;
                        if (!keep) {
                            t->records.events[idx].id = rt->id;
                            t->records.events[idx].action = action;
                            t->records.events[idx].set = set;
                            t->records.events[idx].req0 = r[0];
                            t->records.events[idx].mode = r[1];
                            t->records.events[idx].sub = sub;
                        }
                        ha = (SfCsHa *)(uintptr_t)EGSDisplayGetHAWithType((const uint8_t *)rt->anim, layer);
                        ha->handler = iCASAnimCallbackFcn;
                        ha->eventMask = mask;
                        ha->handlerArg = &t->records.events[idx];
                    }
                }
            }
            if (keep || (layer == 0x8000 && lower == -666) || (layer == 0x4000 && upper == -666)) {
                layer = -1;
            } else if (layer == 0) {
                layer = 0x4000;
            } else if (layer == 0x4000 || lower != 0xFF) {
                layer = 0x8000;
            } else if (upper != lower) {
                layer = 0x4000;
            } else {
                layer = -1;
            }
        } while (layer != -1);
        if (started && (rt->anim->flags & 0x10)) {
            EGSDisplayAnimateHMD((SfHmdRequestView *)rt->anim);
            EGSFrameUpdateHierarchy(rt->anim->frame);
            rt->anim->flags |= 4;
            rt->anim->flags &= ~0x10;
        }
    }
#undef rt
}

/* SF3 unit: i_cas_process_anim_dep | iCASProcessAnimDep */
#include "sf3/recovered.h"

/* iCASProcessAnimDep: SF2 prototype SYPHON.MAP name. For each of the three CAS channels whose
 * request state is 2, applies the requested action, runs the action's dependency callback and/or
 * posts its message, then clears the channel. Table, struct and field names are guesses except
 * gCASAnimDataList. */
typedef struct { int16_t arg; int16_t pad; int16_t callback; int16_t message; } CASAction;
typedef struct { int32_t pad0; uint32_t flags; } CASAnimData;
typedef struct {
    int32_t channel;
    int32_t data[3];
    int32_t state[3];
    int32_t action[3];
    uint8_t pair[3][2];
    uint8_t pad46[2];
    int32_t param[3];
} CASDepState;

extern CASAction *gCASActionList[];      /* guess: 0x8012F480 */
extern CASAnimData *gCASAnimDataList[];
extern void (*gCASDepCallbacks[])(int id, int arg);   /* guess: 0x80115EE4 */
extern void iCASUpdateActionData(uint8_t *gobj, CASAction *action, uint8_t *pair, int param);

void iCASProcessAnimDep(uint8_t *gobj)
{
    CASDepState *dep = (CASDepState *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    int i;

    for (i = 0; i < 3; i++) {
        if (dep->state[i] == 2) {
            CASAction *action = gCASActionList[dep->action[i]];
            CASAnimData *data = gCASAnimDataList[dep->data[i]];
            int param = dep->param[i];
            dep->channel = i;
            iCASUpdateActionData(gobj, action, dep->pair[i], param);
            if (data != NULL && (data->flags & 1) && action->callback != -1)
                gCASDepCallbacks[action->callback](*(int16_t *)(gobj + 2), action->arg);
            if (data != NULL && (data->flags & 2) && action->message != -1)
                SysPostMessage((uint8_t)action->message, 5, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            dep->state[i] = 0;
            dep->data[i] = 255;
            dep->action[i] = 0;
            dep->pair[i][0] = 0;
            dep->pair[i][1] = 0;
            dep->param[i] = 0;
        }
    }
}

/* SF3 unit: cas_process_action_requests | iProcessActionReqList */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_process_action_requests.c,
 * blob c5a3810769f11d6b9a5cb90f6c7b0bfcea872117.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define CAS_REGISTER(reg) __asm__(reg)
#define CAS_KEEP(v) __asm__ ("" : "=r"(v) : "0"(v))
#define CAS_KEEP_PAIR(x, y) __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define CAS_KEEP_WITH_T0_CLOBBER(v) __asm__ ("" : "=r"(v) : "0"(v) : "$8")
#else
#define CAS_REGISTER(reg)
#define CAS_KEEP(v) ((void)0)
#define CAS_KEEP_PAIR(x, y) ((void)0)
#define CAS_KEEP_WITH_T0_CLOBBER(v) ((void)0)
#endif

/* Process each object action request, dispatch its callbacks and messages,
 * then drain the actions queued by those callbacks. */
void iProcessActionReqList(uint8_t *gobj, uint8_t *requests)
{
    typedef struct {
        int16_t objectId, animation, callback, message;
    } Action;
    typedef struct {
        uint8_t pad[6], slots[3], pad09[7];
        int16_t callback;
        uint8_t message;
    } Sequence;
    typedef struct {
        int16_t objectId;
        uint8_t pad02[7], sequence, pad0a[2];
        int32_t state;
        Action *action;
    } Pending;
    typedef struct {
        int32_t slot, sequences[3], ready[3];
        uint8_t pad1c[72];
        int16_t count, pad66;
        Pending pending[1];
    } ActionState;
    typedef struct {
        uint8_t count, pad[3];
        int32_t *actions;
    } RequestList;
    extern Action *gCASActionDataList[];
    extern uint8_t casPendingFlags[];
    extern void (*gCASFuncList[])(int32_t, int32_t);
    extern Sequence *CASGetAnimSequence(Action *, uint8_t, int32_t);
    extern int32_t iCASGetAnimSeqState(uint8_t *, Action *, uint8_t *);
    extern uint8_t iCASIsActionValid(uint8_t *, Action *, uint8_t *);
    extern void iCASProcessAnim(uint8_t *, void *, uint8_t *, int32_t);
    extern void iCASUpdateActionData(uint8_t *, Action *, uint8_t *, int32_t);
    typedef void (*Callback)(int32_t, int32_t);
    struct {
        RequestList *volatile list;
        int32_t pad04;
        volatile uint8_t processed, pad09[7];
        volatile uint8_t callback, pad11[7];
        volatile uint8_t message, pad19[7];
        uint8_t pad20[8]; /* Extent of the native stack scratch area. */
    } scratch;
    uint8_t *object = gobj;
    ActionState *state;
    int32_t actionId;
    int32_t animState;
    uint8_t *animation;
    int32_t i;
    Action *action;
    register int32_t invalid CAS_REGISTER("$8");
    register RequestList *list CAS_REGISTER("$8");
    register int32_t flag CAS_REGISTER("$8");
    const uint8_t *cas;
    register Callback *callbacks CAS_REGISTER("$8");
    int32_t request;

    scratch.list = (RequestList *)requests;
    cas = *(uint8_t **)(*(uint8_t **)(object + 16) + 16);
    state = (ActionState *)(cas + 8);
    do {
        list = scratch.list;
        scratch.processed = 0;
        request = 0;
        if (request < list->count) {
            list = scratch.list;
            do {
                int32_t *slotBase;
                uint8_t *animData;
                register uint32_t actionOffset CAS_REGISTER("$2");
                scratch.callback = 0;
                actionId = list->actions[request];
                *(uint8_t *)&scratch.message = 0;
                if (!actionId)
                    goto next_request;
                actionOffset = (uint32_t)actionId * sizeof(Action *);
                animState = 0;
                animData = *(uint8_t **)(object + 16);
                CAS_KEEP(animData);
                action = *(Action **)((uint8_t *)gCASActionDataList + actionOffset);
                invalid = -1;
                casPendingFlags[actionId] = 0;
                animation = animData + 12;
                if (action->animation != invalid) {
                    animState = iCASGetAnimSeqState(object, action, animation);
                    invalid = -1;
                }
                state->slot = invalid;
                for (i = 0, slotBase = &state->slot; i < 3; ++i, ++slotBase) {
                    int32_t candidate;
                    if (*(volatile int32_t *)(slotBase + 1) == 255)
                        continue;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[0];
                    if (*(volatile int32_t *)(slotBase + 1) == candidate)
                        goto found_slot;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[1];
                    if (*(volatile int32_t *)(slotBase + 1) == candidate)
                        goto found_slot;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[2];
                    if (*(volatile int32_t *)(slotBase + 1) != candidate)
                        continue;
found_slot:
                    state->slot = i;
                    break;
                }
                if (iCASIsActionValid(object, action, animation)) {
                    int32_t slot;
                    iCASProcessAnim(object, action, animation, animState);
                    iCASUpdateActionData(object, action, animation, animState);
                    slot = state->slot;
                    invalid = -1;
                    if (slot == invalid || state->ready[slot] != 1) {
                        flag = 1;
                        scratch.callback = flag;
                        scratch.message = flag;
                    }
                    if (scratch.callback) {
                        uintptr_t index;
                        invalid = -1;
                        index = action->callback;
                        if (index != (uintptr_t)invalid) {
                            index *= sizeof(Callback);
                            CAS_KEEP(index);
                            callbacks = gCASFuncList;
                            CAS_KEEP(callbacks);
                            index += (uintptr_t)callbacks;
                            (*(Callback *)index)(*(int16_t *)(object + 2), action->objectId);
                        }
                    }
                    if (scratch.message) {
                        register int32_t message CAS_REGISTER("$2");
                        invalid = -1;
                        message = action->message;
                        if (message != invalid) {
                            register uint32_t messageByte CAS_REGISTER("$4") = message;
                            int32_t id;
                            CAS_KEEP(messageByte);
                            id = *(int16_t *)(object + 2);
                            SysPostMessage((uint8_t)messageByte, 2, id, id, 0, 0, 0, 0);
                        }
                    }
                    flag = 1;
                    scratch.processed = flag;
                    list = scratch.list;
                    list->actions[request] = 0;
                } else {
                    uint8_t *link = *(uint8_t **)(object + 28);
                    if (link) {
                        int32_t *active = *(int32_t **)(link + 8);
                        if (active && active[12] == actionId)
                            active[12] = 0;
                    }
                }
                if (state->count != 0) {
                    i = 0;
                    if (i < state->count) {
                        int32_t offset = 104;
                        do {
                            Pending *pending = (Pending *)((uint8_t *)state + offset);
                            register Sequence *sequence CAS_REGISTER("$17");
                            int32_t callback;
                            int32_t count;
                            CAS_KEEP(pending);
                            sequence = CASGetAnimSequence(pending->action, pending->sequence, pending->state);
                            callback = sequence->callback;
                            CAS_KEEP_WITH_T0_CLOBBER(callback);
                            invalid = -1;
                            if (callback != invalid) {
                                int32_t owner;
                                int32_t actionOwner;
                                uintptr_t index;
                                Action *pendingAction;
                                callbacks = gCASFuncList;
                                CAS_KEEP(callbacks);
                                pendingAction = *(Action *volatile *)&pending->action;
                                owner = pending->objectId;
                                CAS_KEEP_PAIR(pendingAction, owner);
                                actionOwner = pendingAction->objectId;
                                CAS_KEEP_PAIR(owner, actionOwner);
                                index = (uint32_t)callback * sizeof(Callback);
                                index += (uintptr_t)callbacks;
                                (*(Callback *)(uintptr_t)index)(owner, actionOwner);
                            }
                            if (sequence->message != 0) {
                                int32_t id = *(int16_t *)(object + 2);
                                SysPostMessage(sequence->message, 5, id, id, 0, 0, 0, 0);
                            }
                            count = state->count;
                            CAS_KEEP(count);
                            ++i;
                            offset += sizeof(Pending);
                            if (i >= count)
                                break;
                        } while (1);
                    }
                    state->count = 0;
                }
next_request:
                list = scratch.list;
                ++request;
            } while (request < list->count);
        }
    } while (scratch.processed);
    list = scratch.list;
    list->count = 0;
}

/* SF3 unit: i_cas_copy_request_list | iCASCopyRequestList */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_cascopy_request_list.c; names from the SF2 SYPHON.MAP. */

void iCASCopyRequestList(uint8_t *req)
{
    extern struct { uint8_t count; int *list; } mCASRtBuf;
    extern uint8_t mActFlagList[];
    int i;
    mCASRtBuf.count = req[0];
    for (i = 0; i < req[0]; i++) {
        if (!mActFlagList[(*(int **)(req + 4))[i]]) {
            mActFlagList[(*(int **)(req + 4))[i]] = 1;
            mCASRtBuf.list[i] = (*(int **)(req + 4))[i];
        } else {
            mCASRtBuf.list[i] = 0;
        }
        (*(int **)(req + 4))[i] = 0;
    }
    req[0] = 0;
}

/* SF3 unit: cas_process | CASProcess */
/* CASProcess: names from the SF2 prototype SYPHON.MAP (0x80042928); CASNode layout is a guess. */
#include <stdint.h>
#include <stddef.h>

typedef struct CASNode {
    uint8_t *gobj;
    struct CASNode *prev;
    struct CASNode *next;
} CASNode;

extern CASNode *mCASGobjList;
extern uint8_t gPlayerInfo[]; /* player info records, 1428 bytes each; first word is the player gobj */
extern uint8_t mCASRtBuf[];
extern void EGSListRemove(CASNode **list, CASNode *node);
extern void iCASProcessAnimDep(uint8_t *gobj, int32_t req);
extern void iCASCopyRequestList(int32_t req);
extern void iProcessActionReqList(uint8_t *gobj, uint8_t *buf);

void CASProcess(void)
{
    CASNode *node = mCASGobjList;
    uint8_t *gobj;
    int32_t req;

    while (node != NULL) {
        CASNode *next;
        gobj = node->gobj;
        req = *(int32_t *)(*(uint8_t **)(gobj + 16) + 16);
        next = node->next;
        EGSListRemove(&mCASGobjList, node);
        node = next;
        if (gobj == *(uint8_t **)gPlayerInfo || gobj == *(uint8_t **)(gPlayerInfo + 1428) ||
            (**(int32_t **)(gobj + 28) & 0x80)) {
            iCASProcessAnimDep(gobj, req);
            iCASCopyRequestList(req);
            iProcessActionReqList(gobj, mCASRtBuf);
        }
    }
}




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

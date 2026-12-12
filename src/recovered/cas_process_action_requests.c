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
    extern void iCASProcessAnim(uint8_t *, Action *, uint8_t *, int32_t);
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

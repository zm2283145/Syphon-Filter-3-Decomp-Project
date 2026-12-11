/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_dorp_linked_state.c
 * (blob 131f2fa209c16e2cca5fc25d6bf676c946e61cfd).
 *
 * MIT License
 *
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

void SF3ObjDorpLinkedState(int32_t actor, uint8_t *object, int32_t event, int32_t parameter)
{
    typedef struct {
        uint8_t before[48];
        int32_t linked;
        uint8_t after[24];
    } DoorRecord;
    extern DoorRecord *DoorObjectRecords __asm__("gameObjectsInfo");
    extern uint8_t *DoorPrimaryActor;
    extern uint8_t *DoorSecondActor;
    extern uint8_t gMultiPlayerFlag;
    extern void PathHandleEx(uint8_t *object, int32_t a, int32_t b, int32_t c,
                             int32_t d, int32_t e, uint8_t *state);
    extern int16_t sf_level_index_8012E2C4;
    extern void EGSDisplayRemoveDamage(uint8_t *object);
    extern void SF3ObjDorpChangeSong(uint8_t *object, int32_t event, int32_t parameter);
    extern void ElevatorDoorStopCheck(int32_t actor, int16_t object);
    uint8_t state[2];
    uint8_t *linked;
    int32_t index;
    uint8_t opening = 0;

    state[1] = 0;
    PathHandleEx(object, 0, 1, 0, -1, -1, &state[0]);
    if (event == 15) {
        index = DoorObjectRecords[*(int16_t *)(object + 2)].linked;
        if (index != -1) {
            linked = (uint8_t *)(uintptr_t)gGobjArray[index];
            PathHandleEx(linked, 0, 1, 0, -1, -1, &state[1]);
            if (state[0] != state[1]) {
                uint32_t *data = *(uint32_t **)(object + 12);
                uint32_t *peer = *(uint32_t **)(linked + 12);
                if (state[0]) {
                    register uint32_t low __asm__("$3");
                    register uint32_t high __asm__("$2");
                    peer[0x12c / 4] = data[0x12c / 4];
                    low = object[1];
                    high = linked[1];
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    low &= 0x7f;
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    high = (high & 0x80) | low;
                    __asm__ ("" : "=r"(high) : "0"(high));
                    linked[1] = high;
                } else {
                    register uint32_t low __asm__("$3");
                    register uint32_t high __asm__("$2");
                    data[0x12c / 4] = peer[0x12c / 4];
                    low = linked[1];
                    high = object[1];
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    low &= 0x7f;
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    high = (high & 0x80) | low;
                    __asm__ ("" : "=r"(high) : "0"(high));
                    object[1] = high;
                }
                if (!data[0x124 / 4]) {
                    data[0x124 / 4] = 1;
                    peer[0x124 / 4] = 1;
                } else {
                    data[0x124 / 4] = 0;
                    peer[0x124 / 4] = 0;
                }
            }
        }
    }

    if (!state[0] && !state[1]) {
        SysPostMessage(9, 4, actor, *(int16_t *)(object + 2), 0, 0, 0, 0);
        return;
    }

    index = *(int16_t *)(object + 2);
    {
        register uint32_t flags __asm__("$3") = object[1];
        register uint32_t high __asm__("$2");
        if (flags & 0x7f) {
            high = flags & 0x80;
            __asm__ ("" : "=r"(high) : "0"(high));
            object[1] = high;
        } else {
            __asm__ ("" : "=r"(flags) : "0"(flags));
            high = flags & 0x80;
            __asm__ ("" : "=r"(high) : "0"(high));
            high |= 1;
            __asm__ ("" : "=r"(high) : "0"(high));
            object[1] = high;
            opening = 1;
        }
    }
    do {
        linked = (uint8_t *)(uintptr_t)gGobjArray[index];
        if (linked && linked[0x26] == 8) {
            register uint32_t low __asm__("$3");
            register uint32_t high __asm__("$2");
            linked[0] &= ~8;
            __asm__ ("" : : : "memory");
            low = object[1];
            high = linked[1];
            __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
            low &= 0x7f;
            __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
            high = (high & 0x80) | low;
            __asm__ ("" : "=r"(high) : "0"(high));
            linked[1] = high;
            __asm__ ("" : : : "memory");
            if (opening)
                linked[0] &= ~1;
            if (!(linked[0] & 2)) {
                linked[0] &= 0x7f;
                if (sf_level_index_8012E2C4 == 18)
                    EGSDisplayRemoveDamage(linked);
                linked[0x24] |= 0x80;
            }
            SF3ObjDorpChangeSong(linked, event, parameter);
            if (actor == *(int16_t *)(DoorPrimaryActor + 2)
                    || (gMultiPlayerFlag && actor == *(int16_t *)(DoorSecondActor + 2))) {
                ElevatorDoorStopCheck(actor, *(int16_t *)(linked + 2));
            }
        }
        if (event != 15)
            break;
        index = DoorObjectRecords[index].linked;
    } while (index != -1);
}

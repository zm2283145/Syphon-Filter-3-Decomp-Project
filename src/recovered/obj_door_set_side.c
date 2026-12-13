/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_door.c
 * (OBJ_DOOR_0950), blob a4a83e881ff2b25b86b40e9ad5e7208bf54d0ad3.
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

void SF3ObjDoorSetSide(uint8_t *door, int32_t id)
{
    struct V4 { int32_t x, y, z, pad; };
    struct DoorFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; };
    struct DoorFrame *frame;
    int32_t axis[3];
    int32_t origin[3];
    struct V4 pos;

    frame = *(struct DoorFrame **)(*(uint8_t **)(door + 8) + 0xC);
    axis[0] = frame->m[0][2];
    axis[1] = frame->m[1][2];
    axis[2] = frame->m[2][2];
    axis[1] = -axis[1];
    origin[0] = frame->t[0];
    origin[1] = frame->t[1];
    origin[2] = frame->t[2];
    origin[1] = -origin[1];
    pos = **(struct V4 **)((uint8_t *)(uintptr_t)gGobjArray[id] + 0xC);
    if ((pos.x - origin[0]) * axis[0] + (pos.z - origin[2]) * axis[2] > 0)
        door[0] &= ~0x40;
    else
        door[0] |= 0x40;
}

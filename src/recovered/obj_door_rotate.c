/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_door.c
 * (OBJ_DOOR_0758), blob a4a83e881ff2b25b86b40e9ad5e7208bf54d0ad3.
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

struct DoorSongObject;
extern void SF3ObjDoorChangeSong(struct DoorSongObject *gobj, int32_t a, int32_t b);
extern void ElevatorDoorStopCheck(int32_t sender, int32_t door);
extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
extern void *memset(void *, int, unsigned long);

void SF3ObjDoorRotate(int32_t sender, uint8_t *gobj, int32_t a, int32_t b)
{
    struct Rotation { int32_t x, y, z, pad; } rotation, initial;
    uint8_t wide;
    register uint32_t count __asm__("$2");
    register uint32_t countdown __asm__("$3");
    register int32_t pause __asm__("$4");

    memset(&initial, 0, sizeof(initial));
    initial.x = 0;
    initial.y = !(gobj[0] & 0x40) ? -170 : 170;
    initial.z = 0;
    rotation = initial;
    wide = IsWideDoor(gobj);
    if (wide)
        rotation.y = !(gobj[0] & 0x40) ? -68 : 68;
    EGSFrameRotateLocalYXZ(*(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), &rotation);
    count = gobj[1];
    countdown = (count & 0x7f) - 1;
    count = (count & 0x80) | (countdown & 0x7f);
    gobj[1] = count;
    if (count & 0x7f)
        SysPostMessage(9, 4, sender, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    else {
        gobj[0] = (gobj[0] ^ 0x41) & ~8;
        pause = !wide ? 6 : 15;
        count = pause | (gobj[1] & 0x80);
        gobj[1] = count;
        if (!(gobj[0] & 2))
            gobj[36] |= 0x80;
        SF3ObjDoorChangeSong((struct DoorSongObject *)gobj, a, b);
        if (sender == *(int16_t *)(gPlayerInfo + 2) ||
            (gMultiPlayerFlag && sender == *(int16_t *)(sf_gPlayer2Info + 2)))
            ElevatorDoorStopCheck(sender, *(int16_t *)(gobj + 2));
    }
}

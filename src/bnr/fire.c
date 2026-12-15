/* SF3 unit: obj_fire_dispatch | SF3ObjFireDispatch */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_fire.c
 * at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern void FIREObjInit(uint8_t *gobj);
extern void ParticleFireShow(int16_t index, int32_t *position, int32_t scale, int32_t mode);
extern void ParticleFireHide(int16_t index);
extern void ObjectSmallFireSndStart(uint8_t *gobj);
extern void ObjectSmallFireSndStop(uint8_t *gobj);
extern uint8_t D_801223DC;

void SF3ObjFireDispatch(uint8_t *message)
{
    register SfAddress *objects __asm__("$7") = gGobjArray;
    register uint8_t *gobj __asm__("$16") =
        (uint8_t *)(uintptr_t)objects[*(int32_t *)(message + 8)];
    register uint32_t type __asm__("$6") = *(uint16_t *)message;
    register uint32_t variant __asm__("$5") = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 42];
    register uint32_t showMessage __asm__("$3") = 5;

    if (type == showMessage) {
        int32_t *frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        int32_t position[3];
        register int32_t scale __asm__("$18");
        register int32_t mode __asm__("$17");
        position[0] = frame[5];
        position[1] = frame[6];
        position[2] = frame[7];
        position[1] = -position[1];
        if (variant == 26)
            scale = 2457;
        else if (variant == 27)
            scale = 2048;
        else if (variant == 28)
            scale = 1228;
        else
            scale = 300;
        mode = 2;
        __asm__ ("" : "=r"(mode) : "0"(mode));
        gobj[0] |= 0x40;
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 0, 1);
        ParticleFireShow(*(int16_t *)(gobj + 2), position, scale, mode);
        ObjectSmallFireSndStart(gobj);
    } else if (type == 4) {
        gobj[0] &= ~0x40;
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        ParticleFireHide(*(int16_t *)(gobj + 2));
        ObjectSmallFireSndStop(gobj);
    } else if (type == 24) {
        uint8_t *other = (uint8_t *)(uintptr_t)objects[*(int32_t *)(message + 4)];
        if (*(int16_t *)(*(uint8_t **)(other + 24) + 8) > 0 && !D_801223DC)
            SysPostMessage(12, 4, 666, *(int16_t *)(other + 2), 0, 0, 0, 0);
    } else if (type - 18 < 2 ||
               (type == 40 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0)) {
        gobj[39] |= 2;
        *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = -1;
    } else if (type == 2) {
        FIREObjInit(gobj);
    }
}


/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para_visibility.c
 * (OBJ_PARA_05B8), blob 9e68e04d8fc9f99abc6af9c9e646ab557ffdf349.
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

int32_t SF3ObjParaCheckVisibility(uint8_t *actor)
{
    struct Scratch {
        SfMatrixView32 inverse;
        volatile int32_t facing[3];
        uint32_t unused3c;
        volatile int32_t rotated[3];
        uint32_t unused4c;
        volatile int32_t distance;
        uint32_t unused54;
        uint16_t vertex[4];
        uint32_t gteScratch[4];
    } scratch;
    extern uint8_t *ParaPrimaryActor;
    extern uint8_t *ParaSecondActor;
    extern void SetRotMatrix(SfMatrixView32 *);
    extern void SetTransMatrix(SfMatrixView32 *);
    extern void RotTrans(uint16_t *, volatile int32_t *, uint32_t *);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    register uint8_t *subject __asm__("$17") = actor;
    register int32_t result __asm__("$22") = 0;
    uint8_t *animation;
    uint8_t *physics;
    register uint8_t *face __asm__("$18");
    register const volatile SfMatrixView32 *transform __asm__("$3");
    register SfMatrixView32 *copy __asm__("$16");

    __asm__ ("" : "=r"(subject), "=r"(result) : "0"(subject), "1"(result));
    if (subject == 0)
        return result;
    if (subject != ParaPrimaryActor && subject != ParaSecondActor)
        return result;
    physics = *(uint8_t **)(subject + 0xc);
    if (*(int16_t *)(physics + 0x106) >= *(int16_t *)(physics + 0x10a) - 0xc0)
        goto visible;
    if ((*(uint32_t *)(physics + 0x154) & 0x00100000) == 0)
        goto inspect;
visible:
    result = 1;
    goto done;
inspect:
    copy = &scratch.inverse;
    __asm__ ("" : "=r"(copy) : "0"(copy));
    animation = *(uint8_t **)(subject + 8);
    transform = *(SfMatrixView32 **)(animation + 0xc);
    __asm__ ("" : "=r"(transform) : "0"(transform));
#define COPY_TRANSFORM(type, index, sign) do { \
    register type value __asm__("$2") = ((const volatile type *)transform)[index]; \
    __asm__ ("" : "=r"(value) : "0"(value)); \
    ((volatile type *)&scratch.inverse)[index] = sign value; \
    __asm__ ("" ::: "memory"); \
} while (0)
    COPY_TRANSFORM(uint16_t, 0, +);
    COPY_TRANSFORM(uint16_t, 1, -);
    COPY_TRANSFORM(uint16_t, 2, +);
    COPY_TRANSFORM(uint16_t, 3, -);
    COPY_TRANSFORM(uint16_t, 4, +);
    COPY_TRANSFORM(uint16_t, 5, -);
    COPY_TRANSFORM(uint16_t, 6, +);
    COPY_TRANSFORM(uint16_t, 7, -);
    COPY_TRANSFORM(uint16_t, 8, +);
    COPY_TRANSFORM(uint32_t, 5, +);
    {
        register uint32_t value __asm__("$2") = ((const volatile uint32_t *)transform)[6];
        register SfMatrixView32 *input __asm__("$4") = copy;
        __asm__ ("" : "=r"(value), "=r"(input) : "0"(value), "1"(input));
        value = -value;
        __asm__ ("" : "=r"(value) : "0"(value));
        ((volatile uint32_t *)&scratch.inverse)[6] = value;
        value = ((const volatile uint32_t *)transform)[7];
        ((uint32_t *)&scratch.inverse)[7] = value;
        EGSMath_MatrixInvert(input, copy);
    }
#undef COPY_TRANSFORM
    SetRotMatrix(copy);
    SetTransMatrix(copy);

    scratch.facing[0] = (int16_t)scratch.inverse.rotation[2];
    scratch.facing[1] = (int16_t)scratch.inverse.rotation[5];
    ((int32_t *)scratch.facing)[2] = (int16_t)scratch.inverse.rotation[8];
    FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    animation = *(uint8_t **)(subject + 8);
    face = *(uint8_t **)(animation + 0x28);
    if (face == 0)
        goto revert;
    do {
        register int32_t front __asm__("$5");
        register int32_t up __asm__("$4");
        register int32_t normal __asm__("$3");
        register int32_t facing __asm__("$2");
        register int32_t depth __asm__("$3");
        register int32_t dot __asm__("$2");
        register int32_t left __asm__("$20") = 0;
        register int32_t right __asm__("$19") = 0;
        register int32_t count __asm__("$21");
        register const uint16_t **vertices __asm__("$16");
        register const uint16_t **first __asm__("$3");
        register int32_t i __asm__("$17");
        normal = *(int16_t *)(face + 0x14);
        facing = scratch.facing[0];
        __asm__ ("" : "=r"(normal), "=r"(facing) : "0"(normal), "1"(facing));
        front = normal * facing;
        normal = *(int16_t *)(face + 0x16);
        __asm__ ("" : "=r"(normal), "=r"(front) : "0"(normal), "1"(front) : "memory");
        facing = scratch.facing[1];
        __asm__ ("" : "=r"(facing) : "0"(facing));
        up = normal * facing;
        normal = *(int16_t *)(face + 0x18);
        __asm__ ("" : "=r"(normal), "=r"(up) : "0"(normal), "1"(up) : "memory");
        facing = scratch.facing[2];
        __asm__ ("" : "=r"(facing) : "0"(facing));
        depth = normal * facing;
        __asm__ ("" : "=r"(left), "=r"(right), "=r"(depth)
                    : "0"(left), "1"(right), "2"(depth));
        dot = front + up + depth;
        scratch.distance = dot;
        count = *(int32_t *)(face + 0x1c);
        __asm__ ("" : "=r"(count) : "0"(count));
        first = (const uint16_t **)(face + 0x20);
        if (dot < 0) {
            dot += 0xfff;
            __asm__ ("" : "=r"(dot) : "0"(dot));
        }
        dot >>= 12;
        *(int32_t *)&scratch.distance = dot;
        if (dot < 0) {
            i = 0;
            if (count <= 0)
                goto next_face;
            __asm__ ("" : "=r"(first) : "0"(first));
            vertices = first;
            do {
                int32_t x;
                scratch.vertex[0] = (*vertices)[0];
                scratch.vertex[1] = (*vertices)[1];
                scratch.vertex[2] = (*vertices)[2];
                RotTrans(scratch.vertex, scratch.rotated, scratch.gteScratch);
                if (scratch.rotated[1] > 0 && scratch.rotated[2] > 0) {
                    x = scratch.rotated[0];
                    if (x <= 64)
                        left = 1;
                    if (x >= -64)
                        right = 1;
                    if ((uint8_t)left != 0 && (uint8_t)right != 0) {
                        result = 1;
                        break;
                    }
                }
                ++vertices;
            } while (++i < count);
        }
next_face:
        __asm__ ("" : : "m"(*(int32_t *)&scratch.distance));
        face = *(uint8_t **)(face + 4);
    } while (face != 0 && (uint8_t)result == 0);
revert:
    FriendlyRevertPlayerAndCameraFaceListsAfterUse();
done:
    return result;
}

/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_2810), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaInterpolateRoute(uint8_t *gobj, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern void LevelGetPathInfo(int16_t id, int32_t *first, int32_t *second);
    extern void SF3ObjParaReadRoutePoint(const void *path, int32_t mode, int32_t index, volatile int32_t *out);
    ParaVec d;
    ParaVec r;
    ParaVec v;
    ParaVec w;
    int32_t t[3];
    int32_t c;
    int32_t m;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &t[0], &t[1]);
    gobj = *(uint8_t **)(gobj + 0xC);
    c = *(int32_t *)(gobj + 0x124);
    m = *(int32_t *)(gobj + 0x140);
    v = *(ParaVec *)(gobj + 0x144);
    t[2] = EGSMathFIXDiv(m - *(int32_t *)(gobj + 0x128), m);
    w.x = EGSMathFIXMul(v.x, t[2]);
    w.y = EGSMathFIXMul(v.y, t[2]);
    w.z = EGSMathFIXMul(v.z, t[2]);
    SF3ObjParaReadRoutePoint((const void *)(uintptr_t)t[1], arg, c, &r.x);
    d.x = r.x - w.x;
    d.y = r.y - w.y;
    d.z = r.z - w.z;
    *(ParaVec *)(gobj + 0x130) = d;
}

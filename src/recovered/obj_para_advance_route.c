/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_292C), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

uint8_t SF3ObjParaAdvanceRoute(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t SF3ObjParaCheckRouteCondition(uint8_t *gobj, int32_t mode, int32_t selector);
    extern int32_t SF3ObjParaInitializeRoute(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern void SF3ObjParaInterpolateRoute(uint8_t *gobj, int32_t mode);
    uint8_t *data = *(uint8_t **)(gobj + 12);
    uint8_t result = 0;
    int32_t value;
    int32_t max;

    value = *(int32_t *)(data + 0x128);
    value += *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28);
    max = *(int32_t *)(data + 0x140);
    if (value >= max)
        value = max;
    *(int32_t *)(data + 0x128) = value;
    if (value >= max && !SF3ObjParaCheckRouteCondition(gobj, mode, selector))
        result = SF3ObjParaInitializeRoute(gobj, mode, 0);
    else
        SF3ObjParaInterpolateRoute(gobj, mode);
    return result;
}

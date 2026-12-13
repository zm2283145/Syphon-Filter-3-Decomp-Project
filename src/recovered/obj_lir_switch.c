/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_LIR_0198 in
 * src/recovered/bnr_obj_lir.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern void ObjectSetLightState(uint8_t *gobj, int32_t on);
extern void MultiPlayerIRLensFlare(void *info, uint8_t on, int32_t a, int32_t b);

void SF3ObjLirSwitch(uint8_t *gobj, int32_t msg)
{
    int32_t on = gobj[0] & 0x10;
    int32_t two = gobj[0] & 2;
    if ((on && !two) || (!on && two)) {
        if (msg == 0x3E) {
            ObjectSetLightState(gobj, on);
        } else {
            gobj[0] ^= 2;
            MultiPlayerIRLensFlare(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 4,
                                   on, 0x1800, 0x5A0);
        }
    }
}

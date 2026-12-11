/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_beam.c
 * (OBJ_BEAM_Dispatch), blob c62902f661845bb92c5be9cc0dbacebaea17b8aa.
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

extern void ObjectBeamLightShow(uint8_t *gobj);
extern void ObjectBeamLightHide(uint8_t *gobj);
extern void ObjectBeamRemoveLensFlare(uint8_t *gobj);
extern void SF3ObjBeamShowFlare(int16_t *gobj);
extern void BEAMObjInit(uint8_t *gobj);

void SF3ObjBeamDispatch(uint8_t *message)
{
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    int32_t type = *(uint16_t *)message;
    if (type == 5) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) > 0 && !(gobj[0] & 0x40)) {
            gobj[0] |= 0x40;
            if (gobj[0] & 2)
                ObjectBeamLightShow(gobj);
            SF3ObjBeamShowFlare((int16_t *)gobj);
        }
    } else if (type == 4) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) > 0 && (gobj[0] & 0x40)) {
            uint8_t flags = gobj[0];
            gobj[0] = flags & ~0x40;
            if (flags & 2)
                ObjectBeamLightHide(gobj);
            ObjectBeamRemoveLensFlare(gobj);
        }
    } else if (type == 40) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) <= 0)
            gobj[39] |= 2;
    } else if (type == 2) {
        BEAMObjInit(gobj);
    }
}

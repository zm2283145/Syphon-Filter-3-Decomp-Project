/* SF3 unit: obj_lir_dispatch | SF3ObjLirDispatch */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_lir.c
 * (OBJ_LIR_0000), blob f8477820f8152594900a16d37c9536a458838baf.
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

extern uint8_t *gameObjectsModelInfo;
extern void SF3ObjLirSwitch(uint8_t *gobj, int32_t kind);
extern void LightInitWithKind(uint8_t *gobj, int32_t kind) __asm__("LIGHTObjInit");
extern void InitFunction_07F8C(uint8_t *gobj);

void SF3ObjLirDispatch(uint8_t *msg)
{
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 8)];
    int32_t type = *(uint16_t *)msg;
    int32_t kind = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 42];

    if (type == 5) {
        if (!(gobj[0] & 0x40)) {
            gobj[0] |= 0x40;
            SF3ObjLirSwitch(gobj, kind);
        }
    } else if (type == 4) {
        if (gobj[0] & 0x40) {
            gobj[0] &= ~0x40;
            SF3ObjLirSwitch(gobj, kind);
        }
    } else if (type == 16) {
        if (!(gobj[0] & 0x10)) {
            gobj[0] |= 0x10;
            if ((gobj[0] & 0x40) ||
                !**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76) * 20 + 4))
                SF3ObjLirSwitch(gobj, kind);
        }
    } else if (type == 17) {
        if (gobj[0] & 0x10) {
            gobj[0] &= ~0x10;
            if ((gobj[0] & 0x40) ||
                !**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76) * 20 + 4))
                SF3ObjLirSwitch(gobj, kind);
        }
    } else if (type == 2) {
        if (kind == 0x3E)
            LightInitWithKind(gobj, kind);
        else
            InitFunction_07F8C(gobj);
    }
}

/* SF3 unit: obj_lir_switch | SF3ObjLirSwitch */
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


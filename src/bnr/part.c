/* SF3 unit: obj_part_dispatch | SF3ObjPartDispatch */
#include "sf3/main_names.h"
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_part.c
 * (OBJ_PART_0000), blob 00bc2501de1f3c7acab0c0d8fea1f12c90405e06.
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

extern uint8_t D_80122578;
extern int16_t gWeatherObjID;
extern void ParticleHotbox(int *box, int flag);
extern void VirtualInitWithMessage(uint8_t *info, int32_t value, int32_t kind) __asm__("VIRTUALObjInit");

void SF3ObjPartDispatch(uint8_t *msg)
{
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return (uint8_t *)gameObjectsInfo + id * 76;
    }
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t kind = gameObjectsInfo[value * 76 + 42];

    if (type == 16) {
        if (!(info[36] & 4)) {
            int *box;
            info[36] |= 4;
            box = *(int **)(msg + 16);
            D_80122578 = 0;
            ParticleHotbox(box, 1);
        }
    } else if (type == 17) {
        if (info[36] & 4) {
            info[36] &= ~4;
            if (gWeatherObjID != -1)
                SysPostMessage(25, 5, gWeatherObjID, gWeatherObjID, 0, 0, 0, 0);
            ParticleHotbox(*(int **)(msg + 16), 0);
        }
    } else if (type == 39) {
        *(int32_t *)(uintptr_t)*(SfAddress *)(msg + 12) = info[36];
    } else if (type == 40) {
        info[36] = *(int32_t *)(uintptr_t)*(SfAddress *)(msg + 12);
        if (info[36] & 4)
            info[36] &= ~4;
    } else if (type == 2) {
        VirtualInitWithMessage(info, value, kind);
    }
}


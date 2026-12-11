/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_1F8C), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaStop(uint8_t *chute)
{
    extern SfAddress sf3ObjParaMainWord801223CC;
    extern void MovementRemoveGobj(uint8_t *gobj);
    SfAddress *list = &sf3ObjParaMainWord801223CC;
    SfListNode *node = (SfListNode *)(uintptr_t)EGSListFind(list, 0, (uint32_t)(uintptr_t)chute);
    if (node) {
        int32_t index;
        EGSListRemove(list, node);
        EGSListAdd(&gCounterCallbackList, (uint32_t)(uintptr_t)chute);
        MovementRemoveGobj(chute);
        chute[1] &= 0x7F;
        index = *(int16_t *)(chute + 2);
        SysPostMessage(4, 4, index, index, 0, 0, 0, 0);
    }
}

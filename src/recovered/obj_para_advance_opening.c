/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_02D4), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaAdvanceOpening(uint8_t *chute)
{
    extern int32_t sf3ObjParaMainWord8012243C;
    extern uint8_t *gameObjectsModelInfo;
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void SF3ObjParaUpdateMode(uint8_t *chute, int32_t state);
    extern void SF3ObjParaStop(uint8_t *chute);
    int32_t stage;
    uint8_t *plane;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + sf3ObjParaMainWord8012243C * 76) * 20 + 4) != 0) {
        if (chute[0] == 0) {
            stage = (chute[1] & 0x7F) + 1;
            plane = (uint8_t *)(uintptr_t)gGobjArray[sf3ObjParaMainWord8012243C];
            SF3ObjParaUpdateMode(chute, stage);
            if (stage == 1) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
            } else if (stage == 2) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
                if ((*(uint8_t **)(chute + 8))[0xA] & 8)
                    EGSAnimShowDetailDef(*(uint8_t **)(chute + 8));
            }
            if (stage < 3)
                SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
            else
                SF3ObjParaStop(chute);
        } else {
            chute[0]--;
            SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
        }
    } else {
        SF3ObjParaStop(chute);
    }
}

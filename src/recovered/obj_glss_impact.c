/* Adapted from SF2 src/recovered/bnr_obj_glss_impact.c, OBJ_GLSS_0534.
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
#include "sf3/script.h"

static inline void position(uint8_t *obj, int32_t *out)
{
    uint8_t *node = *(uint8_t **)(obj + 8);
    uint8_t *frame = *(uint8_t **)(node + 12);
    out[0] = *(int32_t *)(frame + 20);
    out[1] = *(int32_t *)(frame + 24);
    out[2] = *(int32_t *)(frame + 28);
    out[1] = -out[1];
}

/* OBJ_GLSS.BNR +0x534. The glass dispatcher calls this impact check at +0x264. */
void SF3ObjGlssImpact(uint8_t *object, int32_t kind, int32_t source)
{
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    int32_t glass[4], other[4];
    uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[source];

    /* The retail code reads the glass position before the actor position. */
    {
        uint8_t *node = *(uint8_t **)(object + 8);
        uint8_t *frame = *(uint8_t **)(node + 12);
        glass[0] = *(int32_t *)(frame + 20);
        glass[1] = *(int32_t *)(frame + 24);
        glass[2] = *(int32_t *)(frame + 28);
        glass[1] = -glass[1];
    }
    position(actor, other);
    if (kind == 37 || ((kind == 43 || glass[1] < other[1] + 105) &&
        ((iBitArrayTest(3, *(uint32_t **)(actor + 16)) && (*(uint8_t **)(actor + 16))[12] == 1)
         || (*(uint8_t **)(actor + 16))[12] == 8
         || iBitArrayTest(10, *(uint32_t **)(actor + 16))))) {
        DamageGOBJ(-1, (int16_t)source, *(int16_t *)(object + 2),
                   *(int16_t *)(*(uint8_t **)(object + 24) + 8), 16);
    }
}

/* Adapted from SF2 src/recovered/bnr_obj_tgt.c, OBJ_TGT_0654.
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
#include <stdint.h>

typedef struct {
    uint8_t state;
    uint8_t reserved[7];
    uint8_t *detail;
    uint8_t reserved2[27];
    uint8_t flags;
} Target;

extern int32_t gExploDir[];
extern void ObjectGetTransformedBoundingBox(Target *, int32_t *);
extern void *ParticleGlassPaneWallShatter(int32_t, Target *, int32_t *, int32_t *, int32_t *);
extern void SysPlaySong(int32_t, int32_t, Target *, int32_t);
extern void CobjRemoveBulletCollisionBoxGobj(Target *);
extern void CobjRemoveCollisionBoxGobj(Target *);
extern void EGSDisplayRemoveDamage(Target *);
extern void EGSAnimShowDetailDef(uint8_t *);

void SF3ObjTgtShatter(Target *target, int32_t shooter)
{
    int32_t bounds[8];

    if (target->state & 0x40) {
        ObjectGetTransformedBoundingBox(target, bounds);
        ParticleGlassPaneWallShatter(shooter, target, bounds, bounds + 4, gExploDir);
        SysPlaySong(0, 45, target, 0);
        CobjRemoveBulletCollisionBoxGobj(target);
        CobjRemoveCollisionBoxGobj(target);
    }

    if (!(target->detail[10] & 8)) {
        target->flags |= 2;
    } else {
        EGSDisplayRemoveDamage(target);
        EGSAnimShowDetailDef(target->detail);
    }
}

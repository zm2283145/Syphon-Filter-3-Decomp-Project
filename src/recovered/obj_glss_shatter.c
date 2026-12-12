/* Adapted from SF2 src/recovered/bnr_obj_glss.c, OBJ_GLSS_06BC.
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
} Glass;

extern int32_t gExploDir[];
extern uint8_t gCameraArray[];
extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
extern void ObjectGetTransformedBoundingBox(Glass *, int32_t *);
extern void *ParticleGlassPaneWallShatter(int32_t, Glass *, int32_t *, int32_t *, int32_t *);
extern void SysPlaySong(int32_t, int32_t, Glass *, int32_t);
extern void CobjRemoveWindowGobj(Glass *);
extern void CobjRemoveCollisionBoxGobj(Glass *);
extern void EGSDisplayRemoveDamage(Glass *);
extern void EGSAnimShowDetailDef(uint8_t *);

void SF3ObjGlssShatter(Glass *glass, int32_t shooter)
{
    int32_t bounds[8];

    if (glass->state & 0x40) {
        ObjectGetTransformedBoundingBox(glass, bounds);
        ParticleGlassPaneWallShatter(shooter, glass, bounds, bounds + 4, gExploDir);
        SysPlaySong(0, 45, glass, 0);
        CobjRemoveWindowGobj(glass);
        CobjRemoveCollisionBoxGobj(glass);
    }

    if (!(glass->detail[10] & 8)) {
        glass->flags |= 2;
        EGSDisplayDeleteAnim(gCameraArray, glass->detail);
    } else {
        EGSDisplayRemoveDamage(glass);
        EGSAnimShowDetailDef(glass->detail);
    }
    glass->state |= 1;
}

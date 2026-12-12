/* Adapted from SF2 movement_gobj_update_position.c and SF1 demo_map_matches.c.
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
#include "sf3/movement_position.h"

/* Reconcile the movement state with its frame and apply Euler or axis-angle rotation. */
void MovementGobjUpdatePosition(uint8_t *gobj, int32_t translation, int32_t rotation)
{
    typedef struct SfMvVec {
        int32_t vx, vy, vz, pad;
    } SfMvVec;
    typedef struct SfMvAxis {
        SfMvVec pos;
        SfMvVec delta;
        uint8_t pad20[32];
        SfMvVec nextPos;
        SfMvVec nextDelta;
        uint8_t pad60[32];
    } SfMvAxis;
    typedef struct SfMvState {
        SfMvAxis move;
        SfMvAxis turn;
    } SfMvState;
    extern const SfMvVec movementPositionZero;
    extern int32_t EGSFrameSetRotationYXZ(void *frame, int reference, SfMvVec *angles);
#define SF_MV (*(SfMvState **)(gobj + 12))
#define SF_FRAME (*(void **)(*(uint8_t **)(gobj + 8) + 12))
    SfMvState *mv = SF_MV;
    SfMvVec prev, actual, delta;
    SfMvVec pos;
    SfMvVec zero = movementPositionZero;

    typedef struct {
        int16_t r[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        int16_t x, y, z, pad;
    } Angle;
    extern int EGSGeometry_RotationMatrixToAngleYXZ(int16_t *, int32_t *);
    extern int32_t EGSFrameSetRotationMatrix(SfFrame *, SfMatrixView32 *, SfMatrixView32 *);
    extern void *memset(void *, int, size_t);
    extern Mat *RotMatrixYXZ(Angle *, Mat *);
    extern void MatrixNormal_0(Mat *, Mat *);
    extern Mat *MulMatrix0(Mat *, Mat *, Mat *);

    extern void EGSQuatFromAngleAxis(int32_t *, int32_t *);
    extern void EGSQuatToMatrixRot(int32_t *, int16_t *);
    Mat mat;
    SfFrame *frame = SF_FRAME;
#define DIFFER(a, b) ((a).vx != (b).vx || (a).vy != (b).vy || (a).vz != (b).vz)
#define ATTACHED (*(int32_t *)((uint8_t *)SF_MV + 0x184))
#define RELATIVE                                                       \
    (ATTACHED ? 0                                                      \
              : (*(uint8_t **)((uint8_t *)frame + 32)                  \
                     ? *(SfFrame **)(*(uint8_t **)((uint8_t *)frame + 32) + 32) \
                     : 0))
#define READ_POS(p)                                                    \
    (p).vx = ((Mat *)frame)->x;                                        \
    (p).vy = ((Mat *)frame)->y;                                        \
    (p).vz = ((Mat *)frame)->z;                                        \
    (p).vy = -(p).vy
#define READ_ROT(m)                                                    \
    m.r[0] = ((Mat *)frame)->r[0];                                     \
    m.r[1] = -((Mat *)frame)->r[1];                                    \
    m.r[2] = ((Mat *)frame)->r[2];                                     \
    m.r[3] = -((Mat *)frame)->r[3];                                    \
    m.r[4] = ((Mat *)frame)->r[4];                                     \
    m.r[5] = -((Mat *)frame)->r[5];                                    \
    m.r[6] = ((Mat *)frame)->r[6];                                     \
    m.r[7] = -((Mat *)frame)->r[7];                                    \
    m.r[8] = ((Mat *)frame)->r[8]
    if ((uint8_t)translation) {
        prev = mv->move.pos;
        READ_POS(actual);
        pos = mv->move.nextPos;
        delta = mv->move.nextDelta;
        mv->move.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx /= 4096;
            delta.vy /= 4096;
            delta.vz /= 4096;
            pos.vx += delta.vx;
            pos.vy += delta.vy;
            pos.vz += delta.vz;
            mv->move.nextPos = pos;
        }
        if (DIFFER(pos, prev) || DIFFER(pos, actual)) {
            if (!ATTACHED || DIFFER(mv->move.nextDelta, *(SfMvVec *)((uint8_t *)mv + 0x164))) {
                EGSFrameSetPosition(frame, RELATIVE, (uint32_t *)&pos);
            } else {
                READ_POS(pos);
                mv->move.nextPos = pos;
            }
            mv->move.pos = pos;
        }
        mv->move.nextDelta = zero;
    }
    if ((uint8_t)rotation)
        switch (*((uint8_t *)mv + 0x101)) {
        /* Apply Euler deltas, wrapping one turn at 4096. */
        case 3:
            prev = mv->turn.pos;
            pos = mv->turn.nextPos;
            delta = mv->turn.nextDelta;
            mv->turn.delta = delta;
            if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
                delta.vx /= 4096;
                delta.vy /= 4096;
                delta.vz /= 4096;
                pos.vx = (pos.vx + delta.vx) & 4095;
                if (pos.vx > 2048) {
                    pos.vx -= 4096;
                }
                pos.vy = (pos.vy + delta.vy) & 4095;
                if (pos.vy > 2048) {
                    pos.vy -= 4096;
                }
                pos.vz = (pos.vz + delta.vz) & 4095;
                if (pos.vz > 2048) {
                    pos.vz -= 4096;
                }
                mv->turn.nextPos = pos;
            }

            if (DIFFER(pos, prev) || ATTACHED) {
                if (!ATTACHED || DIFFER(mv->turn.nextDelta, *(SfMvVec *)((uint8_t *)mv + 0x174))) {
                    EGSFrameSetRotationYXZ(frame, (int)(uintptr_t)RELATIVE, &pos);
                } else {
                    READ_ROT(mat);
                    EGSGeometry_RotationMatrixToAngleYXZ(mat.r, &pos.vx);
                    mv->turn.nextPos = pos;
                }
                mv->turn.pos = pos;
            }
            mv->turn.nextDelta = zero;
            break;
        /* Compose a rotation from the normalized delta and its length. */
        case 7: {
            Mat base, rot;
            Angle small, tmp;
            SfMvVec quat, axis, unit;
            SfMvVec *q;
#ifdef SF_PS1_MATCHING
            register SfMvVec *aa __asm__("$16");
#else
            SfMvVec *aa;
#endif
            int32_t length;
            prev = mv->turn.pos;
            pos = mv->turn.nextPos;
            delta = mv->turn.nextDelta;
            mv->turn.delta = delta;
            if (delta.vx || delta.vy || delta.vz || DIFFER(prev, pos)) {
                if (!(DIFFER(prev, pos))) {
                    EGSFrameUpdateNode(frame);
                    READ_ROT(base);
                } else {
                    memset(&tmp, 0, sizeof(tmp));
                    tmp.x = pos.vx;
                    tmp.y = pos.vy;
                    tmp.z = pos.vz;
                    small = tmp;
                    RotMatrixYXZ(&small, &base);
                }
                length = (int32_t)EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)&delta,
                                                                       (uint32_t *)&unit);
                q = &quat;
                aa = &axis;
                axis.vx = length / 4096;
                axis.vy = unit.vx;
                axis.vz = unit.vy;
                axis.pad = unit.vz;
                EGSQuatFromAngleAxis(&aa->vx, &q->vx);
                /* Preserve a block boundary so GCC recomputes the temporary
                 * matrix address after the conversion call. */
#ifdef SF_PS1_MATCHING
                __asm__("" : : "i"(&&compose));
#endif
                EGSQuatToMatrixRot(&q->vx, rot.r);
#ifdef SF_PS1_MATCHING
            compose:
#endif
                MulMatrix0(&rot, &base, &base);
                MatrixNormal_0(&base, &base);
                EGSGeometry_RotationMatrixToAngleYXZ(base.r, &pos.vx);
                mv->turn.nextPos = pos;
                mv->turn.pos = pos;
                EGSFrameSetRotationMatrix(frame, NULL, (SfMatrixView32 *)&base);
            }
            mv->turn.nextDelta = zero;
            break;
        }
        }
#undef SF_MV
#undef SF_FRAME
#undef ATTACHED
#undef RELATIVE
#undef DIFFER
#undef READ_ROT
#undef READ_POS
}

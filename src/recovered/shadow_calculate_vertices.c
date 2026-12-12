/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/shadow_calculate_vertices.c,
 * blob 5992da11c2952375ac3f57b0890d8c9f1e6e0f81.
 *
 * MIT License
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

/* The SF2 source derives from SF1 sub_80093AC0 (3def13d5, demo_map_matches.c).
 * Five joints and their asymmetric extents determine the four shadow vertices.
 * SF3 also requires the bone matrix list before processing the joints. */
#ifdef SF_PS1_MATCHING
#define SF_SHADOW_REG(reg) __asm__(reg)
#define SF_SHADOW_KEEP3(x, y, z) __asm__("" : : "r"(x), "r"(y), "r"(z))
#define SF_SHADOW_KEEP2(x, y) __asm__("" : : "r"(x), "r"(y))
#else
#define SF_SHADOW_REG(reg)
#define SF_SHADOW_KEEP3(x, y, z) ((void)0)
#define SF_SHADOW_KEEP2(x, y) ((void)0)
#endif

uint8_t iShadowCalculateVertices(void *objArg, void *centerArg, void *pointsArg, int32_t count)
{
    typedef struct SfOlVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfOlVec;
    typedef struct SfOlMat {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfOlMat;
    typedef struct SfOlModel {
        uint8_t pad00[40];
        uint32_t flags;
    } SfOlModel;
    typedef struct SfOlAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        SfOlMat *frame;
        SfOlModel *model;
        uint8_t pad14[4];
        SfOlMat **bones;
    } SfOlAnim;
    typedef struct SfOlObj {
        uint8_t pad00[8];
        SfOlAnim *anim;
        SfOlVec *pos;
        uint8_t pad10[22];
        uint8_t kind;
    } SfOlObj;
    extern const SfOlVec mShadowAxisY;
    extern void SetRotMatrix(SfMatrixView32 *m);
    typedef struct { int8_t data[5]; } JointList;
    extern const JointList shadowJoints;
    extern const SfOlMat shadowZero;
    extern SfOlVec *ApplyRotMatrixLV(SfOlVec *in, SfOlVec *out);
#define SF_OL_FIX(x) ((x) / 4096)
#define SF_OL_HALF(x) ((x) / 2)
#define SF_OL_MIRROR(d, s) ((d)->vx = -(s)->vx, (d)->vy = (s)->vy, (d)->vz = -(s)->vz)
#define obj ((SfOlObj *)objArg)
#define center ((SfOlVec *)centerArg)
#define points ((SfOlVec *)pointsArg)
    int32_t i;

    if ((uint32_t)(obj->kind - 1) < 2) {
        if ((obj->anim->model->flags & 0x400000) && obj->pos != 0 && !(obj->anim->flags & 0x10) && obj->anim->bones != 0) {
            struct ShadowBounds {
                SfOlVec box[2];
                SfOlMat basis;
                JointList joints;
                SfOlVec reach[5], plus[5];
            } bounds;
            enum { SF_SHADOW_REACH_OFFSET = offsetof(struct ShadowBounds, reach),
                   SF_SHADOW_PLUS_OFFSET = offsetof(struct ShadowBounds, plus) };
#define box bounds.box
#define basis bounds.basis
#define reach bounds.reach
#define plus bounds.plus
#define joints bounds.joints
            typedef struct { SfOlVec v[2]; } Pair;
            typedef struct { SfOlVec v[5]; } Limits;
            extern const Pair initialBounds;
            extern const Limits negativeReach, positiveReach;

            *(Pair *)box = initialBounds;
            basis = shadowZero;
            joints = shadowJoints;
            *(Limits *)reach = negativeReach;
            *(Limits *)plus = positiveReach;
            {
                SfOlVec origin;
                SfOlMat local = shadowZero;
                SfOlVec ahead, v, up;
                SfOlVec lo, hi;

                origin = *obj->pos;
                {

                    SfOlMat *frame;

                    up = mShadowAxisY;

                    frame = obj->anim->frame;
                    ahead.vx = frame->m[0][2];
                    ahead.vy = frame->m[1][2];
                    ahead.vz = frame->m[2][2];
                    ahead.vy = -ahead.vy;
                    if (ahead.vy != 0) {
                        ahead.vy = 0;
                        GTEMath_VectorNormal((uint32_t *)&ahead, (uint32_t *)&ahead);
                    }
                    v.vx = ahead.vz;
                    v.vy = 0;
                    v.vz = -ahead.vx;
                    basis.m[0][0] = v.vx;
                    basis.m[1][0] = v.vy;
                    basis.m[2][0] = v.vz;
                    basis.m[0][1] = up.vx;
                    basis.m[1][1] = up.vy;
                    basis.m[2][1] = up.vz;
                    basis.m[0][2] = ahead.vx;
                    basis.m[1][2] = ahead.vy;
                    basis.m[2][2] = ahead.vz;
                }
                TransposeMatrix((uint8_t *)&basis, (uint8_t *)&local);
                local.t[0] = basis.t[0];
                local.t[1] = basis.t[1];
                local.t[2] = basis.t[2];
                SetRotMatrix((SfMatrixView32 *)&local);
                {
                    for (i = 0; i < 5; i++) {
                        int32_t j = joints.data[i];

                        SfOlMat *bone = obj->anim->bones[j];
                        v.vx = bone->t[0];
                        v.vy = bone->t[1];
                        v.vz = bone->t[2];
                        v.vy = -v.vy;
                        v.vx -= origin.vx;
                        v.vy -= origin.vy;
                        v.vz -= origin.vz;
                        ApplyRotMatrixLV(&v, &v);
                        {
                            /* Reach arrays begin at +0x48 and +0x98 in ShadowBounds.
                             * Preserve the shared index and the retail load order. */
                            register uintptr_t off = (i << 4) + (uintptr_t)&bounds;
                            register int32_t vx SF_SHADOW_REG("$5") = v.vx;
                            register int32_t px = ((SfOlVec *)(off + SF_SHADOW_PLUS_OFFSET))->vx;
                            int32_t vz = v.vz;
                            int32_t nx = ((SfOlVec *)(off + SF_SHADOW_REACH_OFFSET))->vx;
                            int32_t highX = vx + px;

                            SF_SHADOW_KEEP3(highX, vz, nx);
                            {
                                int32_t pz = ((SfOlVec *)(off + SF_SHADOW_PLUS_OFFSET))->vz;
                                int32_t nz = ((SfOlVec *)(off + SF_SHADOW_REACH_OFFSET))->vz;
                                int32_t lowX = vx - nx;
                                hi.vx = highX;
                                lo.vx = lowX;
                                {
                                    int32_t highZ = vz + pz;
                                    int32_t lowZ = vz - nz;
                                    hi.vz = highZ;
                                    SF_SHADOW_KEEP2(highZ, nx);
                                    lo.vz = lowZ;
                                }
                            }
                        }
                        if (box[1].vx < hi.vx) {
                            box[1].vx = hi.vx;
                        }
                        if (lo.vx < box[0].vx) {
                            box[0].vx = lo.vx;
                        }
                        if (box[1].vz < hi.vz) {
                            box[1].vz = hi.vz;
                        }
                        if (lo.vz < box[0].vz) {
                            box[0].vz = lo.vz;
                        }
                    }
                }

                /* The projected axes reuse the joint scratch vectors. */
#define ax up
#define az lo
#define ex hi
#define ez reach[0]
#define hx reach[1]
#define hz reach[2]
#define cx reach[3]
#define cz reach[4]
                {
                    ax.vx = basis.m[0][0];
                    ax.vy = basis.m[1][0];
                    ax.vz = basis.m[2][0];
                    az.vx = basis.m[0][2];
                    az.vy = basis.m[1][2];
                    az.vz = basis.m[2][2];
                    ex.vx = ax.vx * ((box[1].vx - box[0].vx) / 2);
                    ex.vy = ax.vy;
                    ex.vz = ax.vz * ((box[1].vx - box[0].vx) / 2);
                    ex.vx = SF_OL_FIX(ex.vx);
                    ex.vy = SF_OL_FIX(ex.vy);
                    ex.vz = SF_OL_FIX(ex.vz);
                    ez.vx = az.vx * ((box[1].vz - box[0].vz) / 2);
                    ez.vy = az.vy;
                    ez.vz = az.vz * ((box[1].vz - box[0].vz) / 2);
                    ez.vx = SF_OL_FIX(ez.vx);
                    ez.vy = SF_OL_FIX(ez.vy);
                    ez.vz = SF_OL_FIX(ez.vz);
                    cx.vx = ax.vx * ((box[1].vx + box[0].vx) / 2);
                    cx.vy = ax.vy;
                    cx.vz = ax.vz * ((box[1].vx + box[0].vx) / 2);
                    cx.vx = SF_OL_FIX(cx.vx);
                    cx.vy = SF_OL_FIX(cx.vy);
                    cx.vz = SF_OL_FIX(cx.vz);
                    cz.vx = az.vx * ((box[1].vz + box[0].vz) / 2);
                    cz.vy = az.vy;
                    cz.vz = az.vz * ((box[1].vz + box[0].vz) / 2);
                    cz.vx = SF_OL_FIX(cz.vx);
                    cz.vy = SF_OL_FIX(cz.vy);
                    cz.vz = SF_OL_FIX(cz.vz);
                }
                center->vx = cx.vx + cz.vx;
                center->vy = cx.vy + cz.vy;
                center->vz = cx.vz + cz.vz;
                hx.vx = SF_OL_HALF(ex.vx);
                hx.vy = ex.vy;
                hx.vz = SF_OL_HALF(ex.vz);
                hz.vx = SF_OL_HALF(ez.vx);
                hz.vy = ez.vy;
                hz.vz = SF_OL_HALF(ez.vz);
                switch (count) {
                case 4:
                    points[0].vx = ez.vx - ex.vx;
                    points[0].vy = ez.vy - ex.vy;
                    points[0].vz = ez.vz - ex.vz;
                    points[1].vx = ez.vx + ex.vx;
                    points[1].vy = ez.vy + ex.vy;
                    points[1].vz = ez.vz + ex.vz;
                    SF_OL_MIRROR(&points[2], &points[0]);
                    SF_OL_MIRROR(&points[3], &points[1]);
                    break;
                default:
                    return 0;
                }
                for (i = 0; i < count; i++) {
                    points[i].vx += center->vx;
                    points[i].vy += center->vy;
                    points[i].vz += center->vz;
                }
                return 1;
            }
        }
    }
    return 0;
#undef SF_OL_FIX
#undef SF_OL_HALF
#undef SF_OL_MIRROR
#undef ax
#undef az
#undef ex
#undef ez
#undef hx
#undef hz
#undef cx
#undef cz
#undef box
#undef basis
#undef joints
#undef reach
#undef plus
#undef obj
#undef center
#undef points
}

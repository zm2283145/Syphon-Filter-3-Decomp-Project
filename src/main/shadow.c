/* SF3 unit: shadow_get_color | iShadowGetColor */
#include "sf3/recovered.h"

/* iShadowGetColor: SYPHON.MAP name (SF2 shadow module order). Shadow colour from the model's bounding box size (clamped, *9/16 grey) and, above a height, the light record's tint (multiplied or replaced). The clamped level is reassigned to size (shares retail's register). Compiler gcc-2.7.2-psx. */

uint8_t iShadowGetColor(uint8_t *gobj, uint8_t *color)
{
    uint8_t *model = *(uint8_t **)(gobj + 8);
    int32_t pos[4];
    uint8_t *light;
    int16_t *box;
    int32_t size;
    int32_t m;
    int32_t level;

    if (*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) {
        int32_t a, b, c;
        box = *(int16_t **)(model + 28);
        light = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
        a = box[3]; b = box[4]; c = box[2];
        if (a < b) {
            a = b;
        }
        size = c;
        if (size < a) {
            size = a;
        }
        size /= 16;
        level = 255;
        if (size < 255) {
            level = size;
        }
        {
            uint8_t shade;
            size = ({ int32_t m_ = -(level > 0); level & m_; });
            shade = size * 9 / 16;
            color[2] = shade;
            color[1] = shade;
            color[0] = shade;
        }
        pos[0] = *(int16_t *)(light + 374);
        pos[1] = *(int16_t *)(light + 380);
        pos[2] = *(int16_t *)(light + 386);
        if (pos[1] >= 3957) {
            if (light[407] == 1) {
                color[0] = color[0] * light[404] / 255;
                color[1] = color[1] * light[405] / 255;
                color[2] = color[2] * light[406] / 255;
            } else {
                color[0] = light[404];
                color[1] = light[405];
                color[2] = light[406];
            }
        }
        return 1;
    }
    return 0;
}
/* SF3 unit: gobj_display_sort_depth | GobjDisplaySortDepth */
#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: sort depth = view depth*3/16 + EGSDisplayHMDSortOffset, clamped by GobjClampByInfoField2 when the gobj has an info record. Compiled with gcc-2.7.2-psx. */

int32_t GobjClampByInfoField2(uint8_t *gobj, int32_t value, int32_t offset);

int32_t GobjDisplaySortDepth(const uint8_t *camera, uint8_t *gobj, uint8_t *view)
{
    int16_t offset = EGSDisplayHMDSortOffset(camera, *(uint8_t **)(gobj + 8));
    int32_t depth = *(int32_t *)(view + 8) * 3 / 16 + offset;
    if (gobj && *(uint8_t **)(gobj + 0x0c) && *(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x160))
        depth = GobjClampByInfoField2(gobj, depth, -1);
    return depth;
}
/* SF3 unit: shadow_build_and_add_polys | iShadowBuildAndAddPolys */
#include "sf3/recovered.h"

/* iShadowBuildAndAddPolys: SYPHON.MAP name by position and shape (SF2 counterpart 396 B: same four-vertex z test, EGSDisplayBuildPoly4FT with a stacked texture record and mode 2, flag 0x02 at poly+19, sort depth at poly+8, EGSDisplayAddPoly). SF3 adds the gobj argument for GobjDisplaySortDepth and stores the camera at poly+52. Texture record field names are guesses. */

typedef struct SfShadowVertex {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfShadowVertex;

typedef struct SfShadowTexture {
    int32_t pad_00[3];
    int32_t mode_0c;
    int16_t clut_x_10;
    int16_t clut_y_12;
    int16_t w_14;
    int16_t h_16;
    int16_t pad_18[2];
    int16_t tpage_x_1c;
    int16_t tpage_1e;
    int32_t pad_20[4];
} SfShadowTexture;

extern void EGSDisplayBuildPoly4FT(uint8_t *packet, int32_t xy0, int32_t xy1, int32_t xy3, int32_t xy2, uint32_t color,
                                   SfShadowTexture *texture, int32_t mode);
extern int32_t GobjDisplaySortDepth(const uint8_t *camera, uint8_t *gobj, uint8_t *view);

int32_t iShadowBuildAndAddPolys(uint8_t *camera, uint8_t *gobj, uint8_t *poly, uint8_t *view, SfShadowVertex *v,
                                int32_t unused, uint8_t *color)
{
    SfShadowTexture tex;
    int32_t result = 0;

    if (v[0].z > 0 && v[1].z > 0 && v[2].z > 0 && v[3].z > 0) {
        tex.mode_0c = 2;
        tex.clut_x_10 = 992;
        tex.clut_y_12 = 288;
        tex.w_14 = 16;
        tex.h_16 = 32;
        tex.tpage_x_1c = 768;
        tex.tpage_1e = 483;
        EGSDisplayBuildPoly4FT(poly + 4, v[0].x - (v[0].y << 16), v[1].x - (v[1].y << 16), v[3].x - (v[3].y << 16),
                               v[2].x - (v[2].y << 16), ((color[2] >> 2) << 16) + ((color[1] >> 2) << 8) + (color[0] >> 2),
                               &tex, 2);
        poly[19] |= 2;
        *(int16_t *)(poly + 8) = GobjDisplaySortDepth(camera, gobj, view);
        EGSDisplayAddPoly(camera, poly + 4);
        *(uint8_t **)(poly + 52) = camera;
        result = 1;
    }
    return result;
}
/* SF3 unit: shadow_calculate_vertices | iShadowCalculateVertices */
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

/* SF3 unit: shadow_build_slot | iShadowBuildSlot */
#include "sf3/recovered.h"

/* iShadowBuildSlot is a descriptive name shared with the SF2 reconstruction.
 * It transforms the four shadow vertices and submits their polygons. */
typedef struct SfShadowVertex {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfShadowVertex;

extern uint8_t iShadowCalculateVertices(void *gobj, void *center, void *verts, int32_t count);
extern uint8_t iShadowGetColor(uint8_t *gobj, uint8_t *color);
extern void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, uint8_t *matrix);
extern void EGSDisplayTransformWorldToScreen(SfShadowVertex *in, SfShadowVertex *out);
extern int32_t iShadowBuildAndAddPolys(uint8_t *camera, uint8_t *gobj, uint8_t *poly, uint8_t *view, SfShadowVertex *v,
                                       int32_t count, uint8_t *color);

uint8_t iShadowBuildSlot(uint8_t *camera, uint8_t *gobj, uint8_t *poly, int32_t count)
{
    SfShadowVertex center;
    SfShadowVertex view;
    SfShadowVertex verts[4];
    SfShadowVertex screen[4];
    uint8_t color[8];
    int32_t i;

    if (gobj != NULL && *(uint8_t **)(gobj + 12) != NULL && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) != NULL
        && iShadowCalculateVertices(gobj, &center, verts, count) && iShadowGetColor(gobj, color)) {
        view.x = 0;
        view.y = 0;
        view.z = *(int32_t *)(poly + 56);
        EGSDisplaySetupTransformLocalToScreen(camera, *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 372);
        if (view.z > 0) {
            for (i = 0; i < count; i++) {
                EGSDisplayTransformWorldToScreen(&verts[i], &screen[i]);
            }
#ifdef SF_PS1_MATCHING
            {
                /* Retail prepares all four register arguments before the stack arguments. */
                register uint8_t *cameraArg __asm__("$4") = camera;
                register uint8_t *gobjArg __asm__("$5") = gobj;
                register uint8_t *polyArg __asm__("$6") = poly;
                register uint8_t *viewArg __asm__("$7") = (uint8_t *)&view;
                __asm__("" : : "r"(cameraArg), "r"(gobjArg), "r"(polyArg), "r"(viewArg));
                return iShadowBuildAndAddPolys(cameraArg, gobjArg, polyArg, viewArg, screen, count, color);
            }
#else
            return iShadowBuildAndAddPolys(camera, gobj, poly, (uint8_t *)&view, screen, count, color);
#endif
        }
    }
    return 0;
}
/* SF3 unit: shadow_remove | iShadowRemove */
#include "sf3/recovered.h"

/* iShadowRemove: SF3 counterpart of the SF2 prototype SYPHON.MAP iShadowRemove (called by ShadowProcess for each of the 6 mShadowPool entries; deletes the shadow's display poly with EGSDisplayDeletePoly). Formerly guessed as PolyOwnerDeletePolys. Compiled with gcc-2.7.2-psx. */

typedef struct SfPolyRec48 {
    int32_t active_00;
    uint8_t opaque_04[44];
} SfPolyRec48;
typedef struct SfPolyOwner {
    uint8_t opaque_00[4];
    SfPolyRec48 recs_04[1];
    void *poly_34;
} SfPolyOwner;

void iShadowRemove(SfPolyOwner *owner)
{
    int32_t i;
    for (i = 0; i < 1; i++) {
        if (owner->recs_04[i].active_00) {
            if (owner->poly_34)
                EGSDisplayDeletePoly(owner->poly_34, &owner->recs_04[i]);
            owner->poly_34 = 0;
        }
    }
}
/* SF3 unit: shadow_is_in_front_of_camera | iShadowIsInFrontOfCamera */
#include "sf3/recovered.h"

/* iShadowIsInFrontOfCamera: SYPHON.MAP name by position and role (SF2 counterpart between iShadowCalculateVertices and iShadowAdd: camera-position minus light-position dot light normal). SF3 rewrote it: first RotTrans of the light position (reject when behind, z <= 0), then the sign of (light - camera) . normal. The light record is gobj->12->344 (+374 normal, +392 position); the double stores of the negated Y components and the stored dot product come from the stacked vector locals. */

typedef struct SfShVec {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfShVec;

typedef struct SfShSVec {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t pad;
} SfShSVec;

extern void RotTrans(SfShSVec *in, SfShVec *out, int32_t *flag);

uint8_t iShadowIsInFrontOfCamera(uint8_t **camera, uint8_t *gobj)
{
    uint8_t *light = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
    SfShVec pos;
    SfShVec out;
    SfShVec cam;
    SfShVec delta;
    SfShVec normal;
    SfShSVec spos;
    int32_t flag[2];
    uint8_t result;

    pos.x = *(int32_t *)(light + 392);
    pos.y = *(int32_t *)(light + 396);
    pos.z = *(int32_t *)(light + 400);
    pos.y = -pos.y;
    spos.x = pos.x;
    spos.y = pos.y;
    spos.z = pos.z;
    RotTrans(&spos, &out, flag);
    if (out.z > 0) {
        uint8_t *view;
        pos.y = -pos.y;
        view = *camera;
        cam.x = *(int32_t *)(view + 20);
        cam.y = *(int32_t *)(view + 24);
        cam.z = *(int32_t *)(view + 28);
        cam.y = -cam.y;
        delta.x = pos.x - cam.x;
        delta.y = pos.y - cam.y;
        delta.z = pos.z - cam.z;
        normal.x = *(int16_t *)(light + 374);
        normal.y = *(int16_t *)(light + 380);
        normal.z = *(int16_t *)(light + 386);
        flag[1] = delta.x * normal.x + delta.y * normal.y + delta.z * normal.z;
        return flag[1] < 0;
    }
    return 0;
}
/* SF3 unit: gobj_get_view_z | GobjGetViewZ */
#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: RotTrans of the gobj position with Y negated, returns the transformed Z. Compiled with gcc-2.7.2-psx. */

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
typedef struct { int16_t vx, vy, vz, pad; } SfSVector;

int32_t GobjGetViewZ(uint8_t *unused, uint8_t *gobj)
{
    extern int32_t RotTrans(SfSVector *v0, SfVector *v1, int32_t *flag);
    SfVector pos;
    SfVector out;
    SfSVector sv;
    int32_t flag;
    pos = *(SfVector *)*(uint8_t **)(gobj + 0x0c);
    pos.vy = -pos.vy;
    sv.vx = pos.vx;
    sv.vy = pos.vy;
    sv.vz = *(int16_t *)&pos.vz;
    RotTrans(&sv, &out, &flag);
    return out.vz;
}
/* SF3 unit: shadow_add | iShadowAdd */
#include "sf3/recovered.h"

/* iShadowAdd: SYPHON.MAP name (SF2 iShadowAdd's front half: null gobj / info / light checks, the gobj model flag 0x08 test and iShadowIsInFrontOfCamera). SF3 split SF2's iShadowAdd: this part records the gobj and its GobjGetViewZ depth in the 60-byte shadow slot; the vertex/colour/poly stage moved to 0x800B1A64, which iShadowAddIfSlotAvailable calls separately. */

typedef struct SfShadow60 {
    uint8_t *gobj_00;
    uint8_t opaque_04[52];
    int32_t depth_38;
} SfShadow60;

extern uint8_t iShadowIsInFrontOfCamera(uint8_t *camera, uint8_t *gobj);
extern int32_t GobjGetViewZ(uint8_t *camera, uint8_t *gobj, SfShadow60 *shadow);

uint8_t iShadowAdd(uint8_t *camera, uint8_t *gobj, SfShadow60 *shadow)
{
    if (gobj != NULL && *(uint8_t **)(gobj + 12) != NULL && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) != NULL
        && !(*(*(uint8_t **)(gobj + 8) + 8) & 8) && iShadowIsInFrontOfCamera(camera, gobj)) {
        shadow->gobj_00 = gobj;
        shadow->depth_38 = GobjGetViewZ(camera, gobj, shadow);
        return 1;
    }
    return 0;
}
/* SF3 unit: shadow_add_if_slot_available | iShadowAddIfSlotAvailable */
#include "sf3/recovered.h"

/* iShadowAddIfSlotAvailable: SYPHON.MAP name by position (SF2 counterpart, same 276 bytes); callee 0x800B1A64 authored name iShadowBuildSlot. */

/* iShadowAddIfSlotAvailable (SYPHON.MAP name by position: the MAP routine between iShadowRemove and ShadowProcess;
 * ShadowProcess calls it once per player with a running slot count). Sets up the world-to-screen transform, offers
 * every gobj on mShadowRequestList to iShadowAdd while fewer than 6 of the mShadowPool slots are used, then runs the
 * build stage (retail 0x800AEEF8, authored name iShadowBuildSlot, mode 4) for each slot filled by this call. The
 * retail body (276 bytes) is larger than the prototype's (124). */

void iShadowAddIfSlotAvailable(SfAddress camera, int32_t *slot)
{
    typedef struct SfShadow60 {
        SfAddress gobj_00;
        uint8_t opaque_04[56];
    } SfShadow60;
    typedef struct SfShadowRequest {
        SfAddress gobj_00;
        SfAddress prev_04;
        struct SfShadowRequest *next_08;
    } SfShadowRequest;
    extern SfShadow60 mShadowPool[];
    extern SfShadowRequest *mShadowRequestList;
    extern void EGSDisplaySetupTransformWorldToScreen(void);
    extern uint8_t iShadowAdd(SfAddress camera, SfAddress gobj, SfShadow60 *shadow);
    extern void iShadowBuildSlot(SfAddress camera, SfAddress gobj, SfShadow60 *shadow, int32_t mode);
    SfShadowRequest *req;
    int32_t i;
    int32_t first = *slot;

    EGSDisplaySetupTransformWorldToScreen();
    for (req = mShadowRequestList; req; req = req->next_08) {
        if (*slot < 6 && iShadowAdd(camera, req->gobj_00, &mShadowPool[*slot]))
            (*slot)++;
    }
    for (i = first; i < *slot; i++) {
        SfShadow60 *sh = &mShadowPool[i];
        iShadowBuildSlot(camera, sh->gobj_00, sh, 4);
    }
}

/* SF3 unit: shadow_process | ShadowProcess */
#include "sf3/recovered.h"

/* ShadowProcess: SF3 counterpart of the SF2 prototype SYPHON.MAP ShadowProcess (same call shape: remove all 6 mShadowPool shadows, add the player shadows through iShadowAddIfSlotAvailable, second player when gMultiPlayerFlag, then EGSListFlush(&mShadowRequestList)); SF3 body is shorter (180 vs 220 bytes), callee names from the SF2 MAP by the same correspondence. */

typedef struct SfShadow60 {
    uint8_t opaque_00[60];
} SfShadow60;

extern SfShadow60 mShadowPool[];
extern uint8_t gPlayerInfo[];
extern uint8_t gMultiPlayerFlag_far[];
extern SfAddress mShadowRequestList;
extern void iShadowRemove(SfShadow60 *shadow);
extern void iShadowAddIfSlotAvailable(SfAddress gobj, int32_t *slot);

void ShadowProcess(void)
{
    int32_t i;
    SfAddress gobj;

    for (i = 0; i < 6; i++)
        iShadowRemove(&mShadowPool[i]);
    gobj = **(SfAddress **)(gPlayerInfo + 0xF8);
    i = 0;
    iShadowAddIfSlotAvailable(gobj, &i);
    if (gMultiPlayerFlag_far[0])
        iShadowAddIfSlotAvailable(**(SfAddress **)(gPlayerInfo + 0x594 + 0xF8), &i);
    EGSListFlush(&mShadowRequestList);
}
/* SF3 unit: shadow_calculate_projection_matrix | ShadowCalculateProjectionMatrix */
#include "sf3/recovered.h"

/* ShadowCalculateProjectionMatrix: SYPHON.MAP name (SF2 prototype 0x800AA240, same callees; rdata initial values referenced as guessed-name constants). */

/* ShadowCalculateProjectionMatrix (SYPHON.MAP name; SF2 prototype 0x800AA240, 1060 bytes, same callees
 * EGSGeometryINT_PointProjectOnPlaneAlongY and EGSMathFIX_VectorScaleToLength). Builds the matrix that projects
 * onto the plane with the given normal along Y: the X and Z unit axes are scaled down, dropped onto the plane (their
 * Y taken from the projection) and scaled back up; when both projections succeed the axes (clamped to a length of
 * 32358 when a component would overflow) and the normal become the matrix columns with a zero translation.
 * Returns whether the projection succeeded. Local names are authored. */

typedef struct SfSpVec { int32_t x, y, z, pad; } SfSpVec;
typedef struct SfSpPlane { SfSpVec point; SfSpVec normal; } SfSpPlane;
typedef struct SfSpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;

extern uint8_t EGSGeometryINT_PointProjectOnPlaneAlongY(SfSpVec *point, SfSpPlane *plane, int32_t *y);
extern void EGSMathFIX_VectorScaleToLength(SfSpVec *vector, int32_t length, SfSpVec *out);
/* The constant initial values (retail .rdata 0x8010E010 and 0x8010E110-0x8010E14F; names are guesses). */
extern const SfSpPlane mShadowZeroPlane;
extern const SfSpVec mShadowAxisY;
extern const SfSpVec mShadowAxisX;
extern const SfSpVec mShadowAxisZ;
extern const SfSpVec mShadowZero;

static inline uint8_t iShadowProjectAxis(SfSpVec *axis, SfSpVec *normal)
{
    SfSpPlane plane;
    int32_t y;
    uint8_t ok;

    axis->x /= 32;
    axis->y /= 32;
    axis->z /= 32;
    plane = mShadowZeroPlane;
    plane.normal = *normal;
    ok = EGSGeometryINT_PointProjectOnPlaneAlongY(axis, &plane, &y);
    axis->x = axis->x;
    axis->y = y;
    axis->z = axis->z;
    axis->x <<= 5;
    axis->y <<= 5;
    axis->z <<= 5;
    return ok;
}

uint8_t ShadowCalculateProjectionMatrix(SfSpVec *normal, SfSpMatrix *matrix)
{
    SfSpVec x = mShadowAxisX;
    SfSpVec y = mShadowAxisY;
    SfSpVec z = mShadowAxisZ;
    SfSpVec t = mShadowZero;
    uint8_t ok;

    ok = iShadowProjectAxis(&x, normal);
    if (ok) {
        ok = iShadowProjectAxis(&z, normal);
        if (ok) {
            y = *normal;
            if (x.x > 32358 || x.x < -32358 || x.y > 32358 || x.y < -32358 || x.z > 32358 || x.z < -32358)
                EGSMathFIX_VectorScaleToLength(&x, 32358, &x);
            if (z.x > 32358 || z.x < -32358 || z.y > 32358 || z.y < -32358 || z.z > 32358 || z.z < -32358)
                EGSMathFIX_VectorScaleToLength(&z, 32358, &z);
            matrix->m[0][0] = x.x;
            matrix->m[1][0] = x.y;
            matrix->m[2][0] = x.z;
            matrix->m[0][1] = y.x;
            matrix->m[1][1] = y.y;
            matrix->m[2][1] = y.z;
            matrix->m[0][2] = z.x;
            matrix->m[1][2] = z.y;
            matrix->m[2][2] = z.z;
            matrix->t[0] = t.x;
            matrix->t[1] = t.y;
            matrix->t[2] = t.z;
        }
    }
    return ok;
}
/* SF3 unit: shadow_projection_translation | ShadowCalculateProjectionMatrixTranslation */
#include "sf3/recovered.h"

typedef struct SfShadowMatrixWords {
    uint32_t word[4];
} SfShadowMatrixWords;

void ShadowCalculateProjectionMatrixTranslation(const uint8_t *shadow,
                                                 uint8_t *projection)
{
    SfShadowMatrixWords matrix = *(const SfShadowMatrixWords *)(uintptr_t)
                                 *(const SfAddress *)(shadow + 0x0c);
    matrix.word[1] = *(const int16_t *)(uintptr_t)
                     (*(const SfAddress *)(shadow + 0x0c) + 0x106);
    *(uint32_t *)(projection + 0x14) = matrix.word[0];
    *(uint32_t *)(projection + 0x18) = matrix.word[1];
    *(uint32_t *)(projection + 0x1c) = matrix.word[2];
}

/* SF3 unit: shadow_set_color | sf_shadow_set_color */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/shadow_set_color.c, SF2 retail 0x800AF980); names from the SF2 SYPHON.MAP. */

/* Authored name: retail-only shadow helper (no SYPHON.MAP counterpart); sets the shadow colour and its code byte. */
void sf_shadow_set_color(uint8_t *gobj, uint8_t *color, int32_t code)
{
    typedef struct { uint8_t r, g, b, cd; } SfColor;
    uint8_t *shadow;
    if (gobj == 0) return;
    gobj = *(uint8_t **)(gobj + 0xC);
    if (gobj == 0) return;
    shadow = *(uint8_t **)(gobj + 0x158);
    if (shadow == 0) return;
    *(SfColor *)(shadow + 0x194) = *(SfColor *)color;
    shadow[0x197] = code;
}

/* SF3 unit: shadow_request_draw | ShadowRequestDraw */
#include "sf3/recovered.h"

/* mShadowRequestList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress mShadowRequestList;

void ShadowRequestDraw(uint32_t request)
{
    EGSListAdd(&mShadowRequestList, request);
}


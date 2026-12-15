/* SF3 unit: billboard_animate | BillboardAnimate */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_billboard_animate.c; names from the SF2 SYPHON.MAP. */

void BillboardAnimate(uint8_t *billboard)
{
    struct banim { unsigned char count; unsigned char delay; short frame; int last; short *uv; };
    extern int dTicks;
    struct banim *anim = *(struct banim **)(billboard + 24);
    uint8_t *poly;
    short *uv;
    int u;
    int v;
    if (!anim->delay)
        return;
    if (dTicks < anim->last + anim->delay)
        return;
    anim->last = dTicks;
    poly = *(uint8_t **)(*(uint8_t **)(billboard + 16) + 32);
    uv = &anim->uv[anim->frame++ * 2];
    u = uv[0] << 1;
    v = uv[1];
    *(int *)(poly + 40) = ((v + 31) << 8) + u + 31;
    *(int *)(poly + 68) = (v << 8) + u;
    *(int *)(poly + 32) = (*(short *)(poly + 34) << 16) + ((v + 31) << 8) + u;
    *(int *)(poly + 36) = (*(short *)(poly + 38) << 16) + (v << 8) + u;
    *(int *)(poly + 60) = (*(short *)(poly + 62) << 16) + (v << 8) + u + 31;
    *(int *)(poly + 64) = (*(short *)(poly + 66) << 16) + ((v + 31) << 8) + u + 31;
    if (anim->frame == anim->count)
        anim->frame = 0;
}

/* SF3 unit: fuzzy_xz_distance_point2_point | FuzzyXZDistancePoint2Point */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_fuzzy_xzdistance_point2_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int FuzzyXZDistancePoint2Point(int *left, int *right)
{
    int x = left[0] - right[0];
    int z;
    int sum;
    int diff;
    int half;
    int quarter;
    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    return sum;
}

/* SF3 unit: sort_gs | SortGs */
/* Adapted from the MIT SF2 team source src/recovered/sf2_sort_gs.c at 1a7b9297. */
#include "sf2/recovered.h"
#include "sf3/gte.h"

typedef struct SgMat {
    union {
        int16_t m[3][3];
        int16_t flat[9];
    } rot;
    int16_t pad;
    int32_t t[3];
} SgMat;
typedef struct SgVec {
    int32_t x, y, z, pad;
} SgVec;
typedef struct SgSVec {
    int16_t x, y, z, pad;
} SgSVec;
typedef struct SgFrame {
    union {
        int16_t m[3][3];
        int16_t flat[9];
    } rot;
    int16_t pad;
    int32_t t[3];
    void *parent;
} SgFrame;
typedef struct SgInfo {
    uint8_t pad0[32];
    void *hmd;
    void *hmd2;
    uint32_t flags;
} SgInfo;
typedef struct SgColor {
    uint8_t pad0[4];
    uint16_t r, g, b;
} SgColor;
typedef struct SgObj {
    void *p0;
    struct SgObj *parent;
    uint8_t flags8, flags9, flags10, flags11;
    SgFrame *frame;
    SgInfo *info;
    uint16_t id;
    union {
        uint16_t h;
        int8_t c;
    } m16;
    int32_t w18;
    SgColor *color;
} SgObj;
typedef struct SgList {
    SgObj *obj;
    uint8_t pad4[4];
    struct SgList *next;
} SgList;
typedef struct SgCamera {
    SgFrame *frame;
    uint8_t pad4[2];
    uint16_t flags;
    uint8_t pad8;
    uint8_t sniper;
    uint8_t pad10[130];
    int32_t p8c;
    uint8_t pad90[12];
    SgObj *p9c;
    uint8_t padA0[260];
    SgObj *p1a4;
} SgCamera;
typedef struct SgOT {
    uint32_t length;
    uint32_t *org;
    uint32_t offset;
    uint32_t point;
    uint32_t *tag;
} SgOT;
typedef struct SgFL {
    int32_t x, y, z;
    union {
        uint32_t word;
        int16_t low;
    } angle;
} SgFL;
typedef struct SgGobj {
    uint8_t pad0[32];
    uint8_t *info;
    uint8_t b24;
} SgGobj;
extern uint32_t gTerrainFog;
extern int32_t gFogFlag;
extern int32_t gDisplayFrameCounter;
extern SgObj *D_80123340;
extern uint8_t D_801221FC;
extern uint32_t *D_80121938;
extern int32_t D_80122230;
extern int16_t D_80122238;
extern SgFL D_80124050[];
extern int16_t D_80121A8C;
extern SgObj *D_801259C0[];
extern int16_t D_801259D8[];
extern uint32_t *D_80125E20[];
extern void *contactList;
extern int32_t dTicks;
extern SgGobj **sg_gGobjArray __asm__("gGobjArray");
extern SgOT sg_gOtbl[] __asm__("gOtbl");
extern int sg_VectorNormal(SgVec *in, SgVec *out) __asm__("GTEMath_VectorNormal");
extern SgObj *sg_GetPointSector(SgCamera *camera, SgVec *pos) __asm__("EGSDisplayGetPointSector");
extern void sg_AnimateHMD(SgObj *obj) __asm__("EGSDisplayAnimateHMD");
extern void EGSMath_RotationMatrixOrthonormalizeYXZ(SgMat *in, SgMat *out);
extern void EGSGeometry_UnitVectorToRotationMatrix(SgVec *v, int a, SgMat *m);
extern void EGSFrameSetRotationMatrix(SgFrame *frame, void *ref, SgMat *m);
extern int FuzzyXZDistancePoint2Point(SgVec *a, SgFL *b);
extern void EGSDisplayTMDSetupGTE(SgFrame *frame);
extern int EGSDisplayTMDOnScreen(int range, int limit);
extern void EGSDisplayCalculateHMDTerrainLighting(void *list, SgObj *obj, SgSVec *col);
extern void BillboardAnimate(SgObj *obj);
extern void EGSFrameUpdateHierarchy(SgFrame *frame);
extern void DoSortHMD(void *hmd, int key, uint32_t *ot, SgObj *obj);
extern void EGSDisplaySortGMD(void *model, int flags, uint32_t *ot, int key);
static inline void SgDir(SgVec *v, SgFrame *f)
{
    v->x = f->rot.m[0][2];
    v->y = f->rot.m[1][2];
    v->z = f->rot.m[2][2];
    v->y = -v->y;
}
static inline void SgFlip(int16_t *d, int16_t *s)
{
    d[0] = s[0];
    d[1] = -s[1];
    d[2] = s[2];
    d[3] = -s[3];
    d[4] = s[4];
    d[5] = -s[5];
    d[6] = s[6];
    d[7] = -s[7];
    d[8] = s[8];
}
static inline void SgSetRot(SgFrame *frame, SgMat *m)
{
    if (!frame->parent)
        SgFlip(frame->rot.flat, m->rot.flat);
    else
        EGSFrameSetRotationMatrix(frame, 0, m);
}
static inline void SgCols(SgMat *m, SgVec *a, SgVec *b, SgVec *c)
{
    m->rot.m[0][0] = a->x;
    m->rot.m[1][0] = a->y;
    m->rot.m[2][0] = a->z;
    m->rot.m[0][1] = b->x;
    m->rot.m[1][1] = b->y;
    m->rot.m[2][1] = b->z;
    m->rot.m[0][2] = c->x;
    m->rot.m[1][2] = c->y;
    m->rot.m[2][2] = c->z;
}
static inline int SgMinI(int a, int b)
{
    if (a < b)
        return a;
    return b;
}
static inline int SgMax(int a, int b)
{
    if (a < b)
        a = b;
    return a;
}
void SortGs(SgCamera *camera, SgList *list, int otIndex)
{
    /* FORCED: Preserve PS1 matrix publication, stack reuse, lighting reloads
       and the separate saved and call-argument lifetimes of the target. */
    SgVec pos;
    SgMat tilt;
    SgMat upright;
    SgMat facing;
    SgVec v;
    SgMat cam;
    SgVec right;
    SgVec up;
    SgVec fwd;
    union {
        SgVec e;
        SgSVec col;
    } work;
    SgInfo *info;
    uint32_t iflags;
    uint32_t *org;
    int sniper;
    int start;
    int far;
    int range;
    int fogOn;
    SgObj *player;
    uint8_t run;
    int camFlags;
    uint8_t same;
    int sectFlag;
    int camSect;
    uint32_t fog;
    int falloff;
    SgObj *sector;
    SgObj *obj;
    SgFrame *frame;

    fog = gTerrainFog;
    start = fog & 0xFFFF;
    sniper = camera->sniper;
    org = sg_gOtbl[otIndex].org;
    if (sniper)
        start += start >> 3;
    falloff = ((int)fog >> 16) - 1;
    fogOn = gFogFlag;
    far = start + ((4096 - start) >> falloff);
    range = far - start;
    player = D_80123340;
    run = D_801221FC;
    same = 0;
    camFlags = camera->flags;
    camSect = camera->p1a4 ? camera->p1a4->info->flags & 0x20000 : 0;
    if (fogOn && range <= 0)
        fogOn = 0;
    SgDir(&v, camera->frame);
    ratan2(v.z, v.x);
    {
        SgFrame *f = camera->frame;
        v.x = f->t[0];
        v.y = f->t[1];
        v.z = f->t[2];
        v.y = -v.y;
    }
    sector = sg_GetPointSector(camera, &v);
    sectFlag = sector ? sector->info->flags & 0x20000 : 666;
    if (sectFlag == camSect && sectFlag != 666)
        same = 1;
    if (gDisplayFrameCounter < 9)
        return;
    D_80121938 = org;
    if (camera->p8c) {
        SgFrame *f = camera->frame;
        {
            SgMat *matrix = &cam;
            cam.rot.m[0][0] = f->rot.m[0][0];
            __asm__("" : : "m"(cam.rot.m[0][0]));
            cam.rot.m[0][1] = -f->rot.m[0][1];
            cam.rot.m[0][2] = f->rot.m[0][2];
            cam.rot.m[1][0] = -f->rot.m[1][0];
            cam.rot.m[1][1] = f->rot.m[1][1];
            cam.rot.m[1][2] = -f->rot.m[1][2];
            cam.rot.m[2][0] = f->rot.m[2][0];
            cam.rot.m[2][1] = -f->rot.m[2][1];
            cam.rot.m[2][2] = f->rot.m[2][2];
            cam.t[0] = f->t[0];
            cam.t[1] = -f->t[1];
            __asm__("" : "=r"(matrix) : "0"(matrix), "m"(cam));
            cam.t[2] = f->t[2];
            EGSMath_RotationMatrixOrthonormalizeYXZ(matrix, matrix);
            right.x = cam.rot.m[0][0];
            right.y = cam.rot.m[1][0];
            right.z = cam.rot.m[2][0];
            up.x = cam.rot.m[0][1];
            up.y = cam.rot.m[1][1];
            up.z = cam.rot.m[2][1];
            fwd.x = cam.rot.m[0][2];
            fwd.y = cam.rot.m[1][2];
            fwd.z = cam.rot.m[2][2];
            right.x = -right.x;
            right.y = -right.y;
            right.z = -right.z;
            right.y = 0;
            sg_VectorNormal(&right, &right);
            fwd.y = 4096;
            fwd.x = -right.z;
            fwd.z = right.x;
            sg_VectorNormal(&fwd, &work.e);
            EGSGeometry_UnitVectorToRotationMatrix(&work.e, 0, &tilt);
        }
        fwd.x = cam.rot.m[0][2];
        fwd.y = cam.rot.m[1][2];
        fwd.z = cam.rot.m[2][2];
        fwd.x = -fwd.x;
        fwd.y = -fwd.y;
        fwd.z = -fwd.z;
        SgCols(&facing, &right, &up, &fwd);
        up.x = 0;
        up.y = 4096;
        up.z = 0;
        fwd.x = -right.z;
        fwd.y = 0;
        fwd.z = right.x;
        SgCols(&upright, &right, &up, &fwd);
    }
    while (list) {
        obj = list->obj;
        info = obj->info;
        iflags = info->flags;
        frame = obj->frame;
        if ((iflags & 0x6000000) && !(obj->flags8 & 8)) {
            /* FORCED: keep the lighting contribution in s6 across target selection. */
            register int add __asm__("$22");
            SgObj *target;
            int objFar;
            int objRange;
            int8_t sortFlags;
            int onRange;
            int addG;
            int addB;
            int idx;
            int spillSlot;
            int depth;
            int16_t off;
            int level;
            int16_t r, g, b;
            int i;

            add = 0;
            target = 0;
            objFar = far;
            objRange = range;
            sortFlags = obj->flags9;
            addG = 0;
            addB = 0;
            idx = -1;
            if (iflags & 0x10000) {
                target = (SgObj *)obj->w18;
                onRange = 2000;
                if (target)
                    onRange = 4500;
                else if (info->hmd2) {
                    if (obj->m16.h & 0x40)
                        SgSetRot(frame, &upright);
                    else
                        SgSetRot(frame, &tilt);
                }
            } else {
                SgGobj *gobj = sg_gGobjArray[obj->id & 0x3FF];
                if (gobj->b24 & 8)
                    SgSetRot(frame, &facing);
                else if (gobj->b24 & 0x20)
                    SgSetRot(frame, &upright);
                onRange = 0x2000;
            }
            /* Reserve the unused compiler spill slot between idx and the OT index. */
            __asm__ volatile("" : "=g"(spillSlot) : : "$2", "$3");
            if (!(iflags & 0x100000)) {
                for (i = 0; i < D_80122230; i++) {
                    register SgVec *pt __asm__("$4") = &pos;
                    register int offLight __asm__("$3") = i * sizeof(SgFL);
                    register SgFL *baseLight __asm__("$2") = D_80124050;
                    register SgFL *e __asm__("$17") = (SgFL *)((uintptr_t)baseLight + offLight);
                    uint8_t flag = e->angle.word >> 31;
                    register int ang __asm__("$23") = e->angle.low;
                    int dist;
                    __asm__("" : "=r"(target) : "0"(target), "r"(pt), "r"(add));
                    {
                        pos.x = frame->t[0];
                        pos.y = frame->t[1];
                        pos.z = frame->t[2];
                        pos.y = -pos.y;
                        dist = FuzzyXZDistancePoint2Point(pt, e);
                    }
                    if (!obj->parent || D_80122238 == i || !(obj->parent->info->flags & 0x100000)) {
                        int close = flag ? (dist < 1281) : (dist < 2081);
                        if (close) {
                            int d;
                            pos.x -= e->x;
                            pos.y -= e->y;
                            pos.z -= e->z;
                            d = ratan2(pos.z, pos.x) - ang;
                            if (d < 0)
                                d += 4096;
                            if (d > 2048)
                                d = 4096 - d;
                            if (d < 600) {
                                int amt = (600 - d) >> SgMax(2, dist >> 9);
                                if (!flag) {
                                    add += amt;
                                    {
                                        int blue = addB;
                                        addG += amt;
                                        __asm__ volatile("" : : "r"(blue) : "memory");
                                        addB = blue + amt;
                                    }
                                } else {
                                    __asm__("" : : "r"(amt));
                                    add = amt >> 2;
                                    addG += amt >> 4;
                                    addB += amt >> 4;
                                }
                            }
                        }
                    }
                }
            }
            if (obj->flags9 & 0x80) {
                objFar += objFar >> 1;
                objRange = objFar - start;
            }
            EGSDisplayTMDSetupGTE(frame);
            if (obj->flags10 & 0x20)
                depth = EGSDisplayTMDOnScreen(onRange, 1024);
            else
                depth = EGSDisplayTMDOnScreen(onRange, sniper ? 140 : 400);
            if (!depth || (fogOn && objFar < depth)) {
                list = list->next;
                continue;
            }
            level = ((obj->flags9 & 0x10) ? (obj->flags9 & 0xF) << 8 : 0xC00);
            level += (unsigned)add << 4;
            {
                int cap = 4095;
                if (level < cap)
                    cap = level;
                level = cap;
            }
            if (camFlags & 0x10) {
                r = 0;
                g = 0x3FF;
                b = (obj->flags11 & 0x80) ? 400 : 0;
            } else if (obj->flags9 & 0x40) {
                int packed = obj->w18;
                int cr, cg, cb;
                if (!packed) {
                    EGSDisplayCalculateHMDTerrainLighting(contactList, obj, &work.col);
                    packed = (work.col.x >> 4) * 65536 + (work.col.y >> 4) * 256 + (work.col.z >> 4);
                    obj->w18 = packed;
                    if (!packed)
                        obj->w18 = 1;
                }
                cr = packed >> 16;
                cg = (packed >> 8) & 0xFF;
                cb = packed & 0xFF;
                r = cr;
                g = cg;
                b = cb;
                if (add) {
                    r = SgMinI(cr + add, 255);
                    g = SgMinI(cg + addG, 255);
                    b = SgMinI(cb + addB, 255);
                }
                r = (uint32_t)r << 4;
                g = (uint32_t)g << 4;
                b = (uint32_t)b << 4;
            } else {
                b = level;
                if (add > 30 && addB < add) {
                    r = SgMax(level >> 6, SgMinI(add, 255)) << 4;
                    b = 0;
                    g = 0;
                } else {
                    g = b;
                    r = b;
                }
            }
            __asm__ volatile("" : : "g"(spillSlot));
            if (fogOn && start < depth && objRange > 0) {
                int t = objFar - depth;
                gte_ldbkdir(r * t / objRange, g * t / objRange, b * t / objRange);
            } else
                gte_ldbkdir(r, g, b);
            obj->flags10 &= 0x7F;
            if (target) {
                SgObj *t = target;
                SgColor *c = t->color;
                if (!run || !t->p0 || !(t->flags8 & 0x40)) {
                    list = list->next;
                    continue;
                }
                if (t == player && !sg_gGobjArray[t->id & 0x3FF]->info[0x3B0]) {
                    list = list->next;
                    continue;
                }
                obj->flags10 = (obj->flags10 & 0xF) | (target->flags10 & 0xF0) | 0x80;
                if (target->flags9 & 0x20)
                    sortFlags |= 0x20;
                if (!(camFlags & 0x10))
                    gte_ldbkdir(c->r, c->g, c->b);
                for (i = 0; i < D_80121A8C; i++) {
                    if (D_801259C0[i] == t) {
                        idx = i;
                        break;
                    }
                }
                off = -60;
                if (!(t->flags11 & 0x10))
                    off = EGSDisplayHMDSortOffset(gCameraArray, (const uint8_t *)t);
                if (depth < 60 && off < 0)
                    off = 0;
            } else if (obj->m16.c == 1)
                off = (int8_t)player->m16.c;
            else if ((iflags & 0x4000000) && (obj->flags10 & 0x40))
                off = 10;
            else if ((iflags & 0x4000000) && (obj->flags11 & 1))
                off = -24;
            else
                off = -10;
            if (same && obj->parent && sectFlag != (obj->parent->info->flags & 0x20000))
                off += 24;
            sg_gOtbl[otIndex].org = org + off;
            if (iflags & 0x10000000)
                BillboardAnimate(obj);
            else if (!(iflags & 0x10000))
                obj->m16.c = 0;
            else if (obj->flags8 & 0x20)
                EGSFrameUpdateHierarchy(frame);
            if (iflags & 0x400000) {
                sg_AnimateHMD(obj);
                DoSortHMD(info->hmd, (uint32_t)camera->flags << 16, sg_gOtbl[otIndex].org, obj);
            } else {
                void *model = (obj->flags10 & 4) ? info->hmd2 : info->hmd;
                if ((iflags & 0x10000) && !target && info->hmd2) {
                    int tick = dTicks & 0xF;
                    int c;
                    if (tick >= 8)
                        c = 4095 - (15 - tick) * 250;
                    else
                        c = 4095 - tick * 250;
                    if (!(camFlags & 0x10))
                        gte_ldbkdir(c, c, c);
                    model = info->hmd2;
                } else if ((iflags & 0x10000) && target == camera->p9c &&
                           *(int32_t *)(sg_gGobjArray[target->id & 0x3FF]->info + 0x21C))
                    sortFlags = 0x42;
                if (idx != -1)
                    EGSDisplaySortGMD(model, obj->flags10, D_80125E20[idx],
                                      ((uint32_t)D_801259D8[idx] << 16) | sortFlags);
                else
                    EGSDisplaySortGMD(model, obj->flags10, sg_gOtbl[otIndex].org, sortFlags);
            }
            if (off)
                sg_gOtbl[otIndex].org = org;
        }
        list = list->next;
    }
    __asm__ volatile("" : : : "$13", "$14", "$15");
}

/* SF3 unit: display_register_level | EGSDisplayRegisterLevel */
#include "sf3/recovered.h"

extern uint32_t sf3_registered_level_word;

void EGSDisplayRegisterLevel(uint32_t value)
{
    sf3_registered_level_word = value;
}

/* SF3 unit: display_init | EGSDisplayInit */
#include "sf3/recovered.h"

/* The array is observed as ten 4-byte heads at a 20-byte stride. */
extern uint16_t gCameraID, gHMDVertTriplets;
extern uint8_t gOtbl[];
extern void EGSDisplayClear(void);
extern void EGSDeviceRender(void);

int32_t EGSDisplayInit(void)
{
    int32_t offset;
    EGSListInit();
    EGSHAnimationInit();
    gCameraID = 0;
    for (offset = 0xB4; offset >= 0; offset -= 0x14)
        *(uint32_t *)(gOtbl + offset) = 0;
    EGSDisplayClear();
    EGSDeviceRender();
    EGSDeviceRender();
    gHMDVertTriplets = 0;
    return 0;
}
/* SF3 unit: display_add_movie | EGSDisplayAddMovie */
#include "sf3/recovered.h"

/* The observed movie field is a halfword at offset 6. */
int32_t EGSDisplayAddMovie(uint8_t *movie)
{
    uint16_t flags = *(uint16_t *)(movie + 6);
    if (flags & 2)
        return 29;
    *(uint16_t *)(movie + 6) = flags | 2;
    return 0;
}

/* SF3 unit: delete_movie | EGSDisplayDeleteMovie */
#include "sf3/recovered.h"

int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    *(uint16_t *)(movie + 6) &= ~2u;
    return 0;
}

/* SF3 unit: egs_display_add_char | EGSDisplayAddChar */
/* EGSDisplayAddChar: name from the SF2 prototype SYPHON.MAP. SF3 first checks the node is not already linked
 * (EGSListIsValidMember, guessed name). */
#include <stdint.h>
typedef uint32_t SfAddress;
extern uint8_t EGSListIsValidMember(SfAddress list, SfAddress node);
extern SfAddress EGSListAdd(SfAddress *list, SfAddress node);
int32_t EGSDisplayAddChar(uint8_t *display, SfAddress *object)
{
    uint8_t found;

    if (*object != 0 && (found = EGSListIsValidMember(*(SfAddress *)(display + 0x94), *object)) != 0) {
        return found;
    }
    *object = EGSListAdd((SfAddress *)(display + 0x94), (SfAddress)(uintptr_t)object);
    return 0;
}

/* SF3 unit: display_delete_char | EGSDisplayDeleteChar */
#include "sf3/recovered.h"

int32_t EGSDisplayDeleteChar(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x94),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

/* SF3 unit: display_add_sprite | EGSDisplayAddSprite */
#include "sf3/recovered.h"

int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)(object + 0x28) = EGSListAdd((SfAddress *)(display + 0x90),
                                              (SfAddress)(uintptr_t)object);
    return 0;
}

/* SF3 unit: display_delete_sprite | EGSDisplayDeleteSprite */
#include "sf3/recovered.h"

int32_t EGSDisplayDeleteSprite(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)(object + 0x28);
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x90),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)(object + 0x28) = 0;
        }
    }
    return 0;
}

/* SF3 unit: egs_display_add_poly | EGSDisplayAddPoly */
/* EGSDisplayAddPoly: name from the SF2 prototype SYPHON.MAP; same shape as EGSDisplayAddChar on the poly list (+0x98). */
#include "sf3/recovered.h"
extern int EGSListIsValidMember(SfAddress list, SfAddress node);

int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *polygon)
{
    uint32_t result = *(SfAddress *)(uintptr_t)polygon;
    SfAddress *object = (SfAddress *)(uintptr_t)polygon;

    if (result != 0 &&
        (result = (uint8_t)EGSListIsValidMember(*(SfAddress *)(display + 0x98), result)) != 0)
        return result;

    *object = EGSListAdd((SfAddress *)(display + 0x98), (SfAddress)(uintptr_t)object);
    return 0;
}

/* SF3 unit: display_delete_poly | EGSDisplayDeletePoly */
#include "sf3/recovered.h"

int32_t EGSDisplayDeletePoly(SfAddress display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(uintptr_t)(display + 0x98),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

/* SF3 unit: display_poly3f | EGSDisplayBuildPoly3F */
#include "sf3/recovered.h"

void EGSDisplayBuildPoly3F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(uint32_t *)packet = 0;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy2;
        *(uint32_t *)(packet + 12) = color | 0x20000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = xy1;
        *(uint32_t *)(packet + 24) = last;
    }
}

/* SF3 unit: display_poly3ft | EGSDisplayBuildPoly3FT */
#include "sf3/recovered.h"

void EGSDisplayBuildPoly3FT(uint8_t *packet, uint32_t color, uint32_t xy0,
                            uint32_t uv0, uint32_t xy1, uint32_t uv1,
                            uint32_t xy2, uint32_t uv2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x07000000;
    *(uint32_t *)packet = 0;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t middle_xy __asm__("$3") =
            *(volatile uint32_t *)&xy1;
        register uint32_t middle_uv __asm__("$8") =
            *(volatile uint32_t *)&uv1;
        register uint32_t last_xy __asm__("$9") =
            *(volatile uint32_t *)&xy2;
        register uint32_t last_uv __asm__("$10") =
            *(volatile uint32_t *)&uv2;
        *(uint32_t *)(packet + 12) = color | 0x24000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = uv0;
        *(uint32_t *)(packet + 24) = middle_xy;
        *(uint32_t *)(packet + 28) = middle_uv;
        *(uint32_t *)(packet + 32) = last_xy;
        *(uint32_t *)(packet + 36) = last_uv;
    }
}

/* SF3 unit: display_poly3g | EGSDisplayBuildPoly3G */
#include "sf3/recovered.h"

void EGSDisplayBuildPoly3G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t color1,
                           uint32_t color2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x06000000;
    *(uint32_t *)packet = 0;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last_xy __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t middle_color __asm__("$8") =
            *(volatile uint32_t *)&color1;
        register uint32_t last_color __asm__("$9") =
            *(volatile uint32_t *)&color2;
        *(uint32_t *)(packet + 12) = color0 | 0x30000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 24) = xy1;
        *(uint32_t *)(packet + 32) = last_xy;
        *(uint32_t *)(packet + 20) = middle_color;
        *(uint32_t *)(packet + 28) = last_color;
    }
}

/* SF3 unit: display_poly4f | EGSDisplayBuildPoly4F */
#include "sf3/recovered.h"

void EGSDisplayBuildPoly4F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3)
{
    *(uint32_t *)(packet + 8) = 0x05000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x28000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
    {
        register uint32_t third __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth __asm__("$5") = *(volatile uint32_t *)&xy3;
        *(volatile uint16_t *)(packet + 6) = 4;
        *(uint32_t *)(packet + 24) = third;
        *(uint32_t *)(packet + 28) = fourth;
    }
}

/* SF3 unit: display_poly4f_trans | EGSDisplayBuildPoly4FTrans */
#include "sf3/recovered.h"

void EGSDisplayBuildPoly4FTrans(uint8_t *packet, uint32_t color, uint32_t xy0,
                                uint32_t xy1, uint32_t xy2, uint32_t xy3,
                                uint32_t blend_mode)
{
    register uint8_t *output __asm__("$8") = packet;
    *(uint32_t *)(output + 8) = 0x05000000;
    *(uint32_t *)output = 0;
    *(volatile uint16_t *)(output + 4) = 0;
    {
        register uint32_t third __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth __asm__("$4") = *(volatile uint32_t *)&xy3;
        register uint32_t mode __asm__("$9") =
            *(volatile uint32_t *)&blend_mode;
        *(uint32_t *)(output + 12) = color | 0x28000000;
        *(uint32_t *)(output + 16) = xy0;
        *(uint32_t *)(output + 20) = xy1;
        *(uint32_t *)(output + 24) = third;
        *(uint32_t *)(output + 28) = fourth;
        if (mode < 4) {
            *(uint16_t *)(output + 6) = mode;
            output[15] |= 2;
        } else {
            *(uint16_t *)(output + 6) = 4;
        }
    }
}

/* SF3 unit: egs_display_build_poly4ft | EGSDisplayBuildPoly4FT */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80012B88 (372 bytes). EGSDisplayBuildPoly4FT: SF2 prototype SYPHON.MAP name (opcode-shape 1.000, 372 B);
 * SF1 retail twin 0x800C7D8C (340 B, shape 0.843). Built from the SF1 Claude match-main round-4 form (SF1
 * src/recovered/claude_main_r4.c, 2026-12-06): builds a textured POLY_FT4 packet (length 9, code 0x2C) from four
 * packed xy words, a colour and a texture record: tpage via GetTPage, u/v from the texture position in its page
 * (scaled by the 4/8/16-bit mode), the CLUT word and the far texture corner. SF3 additions: packet header halfwords +4
 * = 0 / +6 = 4 and the semi-transparency bit (code |= 2) unless the blend mode is 4. KEY: the packet as a typed struct
 * parameter and the shift initialisation before the colour store (this places the stack-argument loads as retail
 * does). Texture field names are guesses. Whole function rebuilds byte-exact. */

typedef struct SfFt4 {
    int16_t h0, h2;
    int16_t h4, h6;
    uint32_t len;
    uint32_t code;
    uint32_t xy0;
    uint8_t u0;
    uint8_t v0;
    uint16_t clut;
    uint32_t xy1;
    uint8_t u1;
    uint8_t v1;
    uint16_t tpage;
    uint32_t xy2;
    uint8_t u2;
    uint8_t v2;
    uint16_t pad26;
    uint32_t xy3;
    uint8_t u3;
    uint8_t v3;
    uint16_t pad2E;
} SfFt4;
typedef struct SfFtTex {
    uint8_t pad00[12];
    uint32_t pmode;
    int16_t px;
    int16_t py;
    uint16_t pw;
    uint16_t ph;
    uint8_t pad18[4];
    uint16_t cx;
    uint16_t cy;
} SfFtTex;

void EGSDisplayBuildPoly4FT(SfFt4 *p, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t color, uint8_t *texture, int32_t abr)
{
    SfFtTex *tex = (SfFtTex *)texture;
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t py;
    int32_t w;
    int32_t h;
    int32_t uEnd;
    int32_t vEnd;
    int32_t u;
    int32_t v;

    p->len = 0x09000000;
    p->h4 = 0;
    p->h6 = 4;
    shift = 0;
    p->code = color | 0x2C000000;
    if (abr != 4) {
        ((uint8_t *)p)[15] |= 2;
    }
    p->xy0 = xy0;
    p->xy1 = xy1;
    p->xy2 = xy2;
    p->xy3 = xy3;
    mode = tex->pmode & 3;
    if (mode == 0) {
        shift = 2;
    } else if (mode == 1) {
        shift = 1;
    }
    tpage = (uint16_t)GetTPage(mode, abr, tex->px, tex->py);
    if (tpage < 16) {
        u = (tex->px - (tpage << 6)) << shift;
    } else {
        u = (tex->px - ((tpage - 16) << 6)) << shift;
    }
    py = tex->py;
    if (py < 0x100) {
        v = py;
    } else {
        v = py - 0x100;
    }
    w = (tex->pw << shift) - 1;
    h = tex->ph - 1;
    p->u0 = u;
    p->v0 = v;
    p->clut = (tex->cy << 6) | ((tex->cx >> 4) & 0x3F);
    p->v1 = v;
    p->tpage = tpage;
    p->u2 = u;
    uEnd = u + w;
    vEnd = v + h;
    p->u1 = uEnd;
    p->v2 = vEnd;
    p->u3 = uEnd;
    p->v3 = vEnd;
}

/* SF3 unit: display_poly4g | EGSDisplayBuildPoly4G */
#include "sf3/recovered.h"

void EGSDisplayBuildPoly4G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3,
                           uint32_t color1, uint32_t color2, uint32_t color3)
{
    *(uint32_t *)(packet + 8) = 0x08000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color0 | 0x38000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 24) = xy1;
    {
        register uint32_t third_xy __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth_xy __asm__("$5") = *(volatile uint32_t *)&xy3;
        register uint32_t second_color __asm__("$6") =
            *(volatile uint32_t *)&color1;
        register uint32_t third_color __asm__("$7") =
            *(volatile uint32_t *)&color2;
        register uint32_t fourth_color __asm__("$8") =
            *(volatile uint32_t *)&color3;
        *(volatile uint16_t *)(packet + 6) = 4;
        *(uint32_t *)(packet + 32) = third_xy;
        *(uint32_t *)(packet + 40) = fourth_xy;
        *(uint32_t *)(packet + 20) = second_color;
        *(uint32_t *)(packet + 28) = third_color;
        *(uint32_t *)(packet + 36) = fourth_color;
    }
}

/* SF3 unit: display_lineg | EGSDisplayBuildLineG */
#include "sf3/recovered.h"

void EGSDisplayBuildLineG(uint8_t *packet, uint32_t color0, uint32_t xy0,
                          uint32_t color1, uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(uint32_t *)packet = 0;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy1;
        *(uint32_t *)(packet + 12) = color0 | 0x50000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 24) = color1;
        *(uint32_t *)(packet + 20) = last;
    }
}

/* SF3 unit: display_small_packets | EGSDisplayBuildLineF EGSDisplayBuildTile1 */
#include "sf3/recovered.h"

void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0,
                          uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x03000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x40000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
}

void EGSDisplayBuildTile1(uint8_t *packet, uint32_t color, uint32_t xy)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x02000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x68000000;
    *(uint32_t *)(packet + 16) = xy;
}

/* SF3 unit: egs_display_add_anim | EGSDisplayAddAnim */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_add_anim.c; names from the SF2 SYPHON.MAP. */

int EGSDisplayAddAnim(char *camera, SfAddress *anim)
{
    unsigned int flags;
    if (*(int *)(camera + 0x14))
        return 0;
    if (anim == 0)
        return 1;
    if (anim[0])
        return 0;
    flags = *(unsigned int *)(anim[4] + 0x28);
    if (flags & 0x800000)
        return 0;
    if ((flags & 0x2400000) == 0x400000)
        ((uint8_t *)anim)[8] |= 0x10;
    anim[0] = EGSListAdd((SfAddress *)(camera + 0x8c), (uint32_t)anim);
    return 0;
}

/* SF3 unit: egs_display_delete_anim | EGSDisplayDeleteAnim */
#include "sf3/recovered.h"
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Authored views: a display keeps
 * a busy word at +0x14 and its animation list head at +0x8c; an animation's
 * first word is its list node and +0x10 points at a definition whose flag
 * word at +0x28 marks hierarchical animations (bit 22). */
int EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim)
{
    unsigned int flags;
    uint8_t *ha;
    if (*(int *)(display + 0x14) == 0) {
        if (anim == NULL)
            return 1;
        flags = *(unsigned int *)(*(uint8_t **)(anim + 0x10) + 0x28);
        if (*(void **)anim != NULL) {
            if (flags & 0x400000) {
                goto check;
                do {
                    EGSDisplayHAStop(anim, *(short *)(ha + 4));
                check:
                    ha = (uint8_t *)(uintptr_t)EGSDisplayGetHA(anim, -1);
                } while (ha != NULL);
            }
            EGSListRemove((SfAddress *)(display + 0x8c), *(SfListNode **)anim);
            *(void **)anim = NULL;
        }
    }
    return 0;
}
/* SF3 unit: display_clear | EGSDisplayClear */
#include <stdint.h>

/* Names are SF2 prototype SYPHON.MAP / PsyQ libgpu names. */
typedef struct SfRect16 {
    int16_t x, y, w, h;
} SfRect16;

extern void EGSDeviceGraphicsGetResolution(uint16_t *width, uint16_t *height);
extern int32_t ClearImage(SfRect16 *rect, uint8_t r, uint8_t g, uint8_t b);
extern int32_t DrawSync(int32_t mode);

int32_t EGSDisplayClear(void)
{
    SfRect16 rect;
    uint16_t width, height;
    EGSDeviceGraphicsGetResolution(&width, &height);
    rect.y = 0;
    rect.x = 0;
    rect.w = width;
    rect.h = height * 2;
    ClearImage(&rect, 0, 0, 0);
    return DrawSync(0);
}
/* SF3 unit: egs_display_find_sector_with_light | EGSDisplayFindSectorWithLight */
/* EGSDisplayFindSectorWithLight: name by position from the SF2 prototype SYPHON.MAP; returns 0 when the light id is in
 * the object's sector light list, 9 when absent, 25 when the sector pointer is invalid (meanings guessed). */
#include <stdint.h>
#include <stddef.h>
extern uint16_t *EGSDisplayGetSectorLightArray(int32_t sector);

int EGSDisplayFindSectorWithLight(uint8_t *obj, int light)
{
    int32_t sector = *(int32_t *)(*(uint8_t **)(obj + 16) + 32) | 0x80000000;
    uint16_t *lights;
    int i;

    if ((sector >> 24) != -128)
        return 25;
    lights = EGSDisplayGetSectorLightArray(sector);
    if (lights != NULL) {
        for (i = 0; i < 32; i += 2) {
            if ((lights[i] & 0x7FFF) == light)
                return 0;
            if ((int16_t)lights[i] == -1)
                return 9;
        }
    }
    return 9;
}




/* SF3 unit: egs_display_run_texture_animations | EGSDisplayRunTextureAnimations */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_run_texture_animations.c; names from the SF2 SYPHON.MAP. */

void EGSDisplayRunTextureAnimations(void)
{
    struct rect { short x, y, w, h; };
    struct texanim { int a; unsigned char count; unsigned char width; unsigned char height; char pad; short frame; short pad2; int last; short *dest; short *frames; unsigned char *delays; };
    extern uint8_t *gTextureAnimationList;
    extern int dTicks;
    extern void MoveImage(struct rect *, int, int);
    uint8_t *node;
    struct texanim *anim;
    struct rect r;
    int frame;
    short *pos;
    for (node = gTextureAnimationList; node; node = *(uint8_t **)(node + 8)) {
        anim = *(struct texanim **)node;
        frame = anim->frame;
        r.w = anim->width >> 1;
        r.h = anim->height;
        if (!anim->delays)
            return;
        if (dTicks < anim->last + anim->delays[frame])
            return;
        anim->last = dTicks;
        pos = &anim->frames[frame * 2];
        r.x = pos[0];
        r.y = pos[1];
        MoveImage(&r, anim->dest[0], anim->dest[1]);
        if (++anim->frame == anim->count)
            anim->frame = 0;
    }
}

/* SF3 unit: add_primitive | a_prim */
#include "sf3/recovered.h"

void a_prim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask __asm__("$6") = 0x00ffffffu;
    register uint32_t high_mask __asm__("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head __asm__("$5");
    register uint32_t second __asm__("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
    __asm__ volatile ("" ::: "memory");
}

/* SF3 unit: i_egs_display_sort | iEGSDisplaySort */
#include "sf2/recovered.h"

/* iEGSDisplaySort 0x80013154 (1,652 B; SF2 name of the verified twin SF2 0x80013040, i_egs_display_sort.c, round 177).
 * SF2 form with the SF3 additions written as C: the IR-goggle sprite packet redirect (cam flags bit 2 with display mode
 * 4: sprites go to 0x1D124 + screen * 512 past the IR packet base, restored afterwards, no overflow test while active),
 * the two zeroed scene words before sortScene, and the sorter call addresses (sortAlternate 0x80019C10, sortScene
 * 0x8001CE70, sortScratch 0x80011508).
 *
 * FORCED: 9 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *   1 scratch_call_asm: sortScratch is called inside SF_SCRATCHPAD_CALL3 (scratchpad stack switch + 3 argument moves +
 *     jal + restore, retail 0x800134DC-0x80013504). The switch-only form (ENTER/LEAVE asm around a plain C call,
 *     local/r15 ds1.c/ds2.c) cannot match: gcc reloads the spilled scene pointer from 56(sp) AFTER sp has moved to the
 *     scratchpad (wrong code) and fills the jal delay slot.
 *   2 register hints shift=$6 / one=$4 + 1 empty asm keep-live of shift + 1 volatile empty asm barrier on limit after
 *     the depth computation (prologue order and registers);
 *   1 register hint words=$3 + 1 empty asm barrier (poly loop: words loaded first into v1, op in a0);
 *   2 register hints value=$2 / bucket=$4 in the char loop (constant 102 not hoisted, constant 4 rematerialised).
 *   Natural attempts: ~30 compiles (declaration/assignment orders, one-variable, depth placement, op/words typing and
 *   order, SF2 slot/layer/index locals - kept, they are plain C). Best natural (with the call block) 1,648 B, 6 hunks.
 */

#include "sf3/scratchpad.h"
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_CALL3(fn, a0, a1, a2)                                  \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\t"        \
                      "jal " #fn "\n\t" SF_SCRATCHPAD_STACK_LEAVE_ASM        \
                      : : "r" (a0), "r" (a1), "r" (a2)                       \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_CALL3(fn, a0, a1, a2) fn(a0, a1, a2)
#endif

int iEGSDisplaySort(uint8_t *cam, uint8_t alternate)
{
    typedef struct Node {
        uint8_t *item;
        int32_t pad;
        struct Node *next;
    } Node;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        char bytes[8];
    } Message;
    typedef struct {
        uint32_t length;
        uint32_t *org;
        uint32_t offset, point, tag;
    } OT;
    extern OT tables[] __asm__("gOtbl");
    extern uint8_t *gOutPacket[], *GsOUT_PACKET_P, *packetLimit;
    extern int16_t bufferIndex, tableIndex, screenIndex;
    extern int32_t gPacketAreaSize, packetOverflow, counter1, counter2, page, displayMode;
    extern int32_t D_8001D7A8, D_8001D7AC;
    extern uint8_t *irPacketBase;
    extern uint8_t reserveMore;
    extern Vec upVector, lightVector[];
    extern uint8_t lightDefault[];
    extern Message lastMessage, badPacket;
    extern void OuterProduct12(Vec *, Vec *, Vec *);
    extern void GsSetFlatLight(int, void *);
    extern void sortSprite(uint8_t *, OT *, uint16_t);
    extern void sortFast(uint8_t *, OT *, uint16_t);
    extern void sortAlternate(uint8_t *, Node *, int);
    extern void InitPointSources(uint8_t *);
    extern void initLighting(uint8_t *);
    extern void sortScene(uint8_t *, Node *, int);
    extern void sortScratch(uint8_t *, Node *, int);
    extern void setPage(uint8_t *, int, int, int);
#define GET(t, p, n) (*(t *)((p) + (n)))
    int depth;
    int idx = bufferIndex;
    Node *sprites = GET(Node *, cam, 144);
    Node *chars = GET(Node *, cam, 148);
    register int shift __asm__("$6") = cam[10];
    Node *scene;
    uint8_t *limit;
    uint8_t *end;
    uint8_t *packet;
    uint8_t *saved;
    Node *polys;
    uint8_t kind;
    uint16_t flags;
    uint8_t *frame;
    register int one __asm__("$4");
    int area, more;
    one = 1;
    __asm__ volatile("" : : "r"(shift));
    limit = gOutPacket[idx];
    area = gPacketAreaSize;
    depth = one << shift;
    __asm__ volatile("" : "=r"(limit) : "0"(limit) : "memory");
    scene = GET(Node *, cam, 140);
    limit += area;
    more = reserveMore;
    saved = 0;
    counter1 = 0;
    counter2 = 0;
    if (more)
        limit -= 4096;
    else
        limit -= 1024;
    frame = GET(uint8_t *, cam, 156);
    end = packetLimit = limit;
    if (frame) {
        Vec axis, up = upVector;
        uint8_t *matrix = GET(uint8_t *, GET(uint8_t *, cam, 156), 12);
        axis.x = GET(int16_t, matrix, 4);
        axis.y = GET(int16_t, matrix, 10);
        axis.z = GET(int16_t, matrix, 16);
        axis.y = 0;
        OuterProduct12(&axis, &up, lightVector);
        GsSetFlatLight(0, lightDefault);
        GsSetFlatLight(1, lightVector);
        GsSetFlatLight(2, lightDefault);
    }
    if (sprites) {
        if ((GET(uint16_t, cam, 6) & 4) && displayMode == 4) {
            saved = GsOUT_PACKET_P;
            GsOUT_PACKET_P = irPacketBase + 0x1d124 + screenIndex * 512;
        }
        for (; sprites; sprites = sprites->next) {
            uint8_t *sprite = sprites->item;
            uint8_t *packet = GsOUT_PACKET_P;
            if (!saved && packet + 64 > end) {
                packetOverflow = 1;
                break;
            }
            if (GET(uint32_t, sprite, 36) >= depth)
                GET(uint32_t, sprite, 36) = depth - 1;
            if (GET(uint16_t, sprite, 12) < 32) {
                if (cam[9] == 1)
                    sortSprite(sprite, &tables[tableIndex], GET(uint16_t, sprite, 36));
                else {
                    int slot;
                    packet[3] = 1;
                    slot = tableIndex;
                    GET(uint32_t, packet, 4) = 0xe1000200;
                    a_prim(tables[slot].org + GET(uint32_t, sprite, 36), (uint32_t *)packet);
                    {
                        uint16_t layer;
                        int index;
                        layer = GET(uint16_t, sprite, 36);
                        index = tableIndex;
                        GsOUT_PACKET_P = packet + 8;
                        sortFast(sprite, &tables[index], layer);
                    }
                }
            }
        }
    }
    if (saved)
        GsOUT_PACKET_P = saved;
    kind = cam[9];
    flags = GET(uint16_t, cam, 6);
    if (!(flags & 2) && scene) {
        if (alternate)
            sortAlternate(cam, scene, tableIndex);
        else if (!kind || (flags & 512)) {
            InitPointSources(cam);
            initLighting(cam);
        }
        D_8001D7A8 = 0;
        D_8001D7AC = 0;
        sortScene(cam, scene, tableIndex);
        /* original inline asm: scratchpad stack switch around sortScratch (retail 0x800134DC-0x80013504) */
        /* FORCED scratch_call_asm: scratchpad stack switch + call (retail 0x800134DC-0x80013504) */
        SF_SCRATCHPAD_CALL3(sortScratch, cam, scene, (uint16_t)tableIndex);
    }
    packet = GsOUT_PACKET_P;
    if (chars) {
        uint32_t *head = tables[tableIndex].org;
        for (; chars; chars = chars->next) {
            uint8_t *ch = chars->item;
            if (packet > end) {
                packetOverflow = 1;
                break;
            }
            EGSMiscMemcpy(packet, ch, 4);
            {
                register unsigned value __asm__("$2");
                register uint32_t *bucket __asm__("$4");
                uint8_t *submit;
                uint8_t *out;
                out = packet;
                bucket = head;
                submit = packet;
                out[3] = 4;
                out[7] = 102;
                value = ch[14];
                GET(int16_t, out, 16) = value;
                GET(int16_t, out, 18) = ch[15];
                value = 30960;
                GET(int16_t, out, 14) = value;
                a_prim(bucket, (uint32_t *)submit);
                packet += 20;
            }
        }
        packet[3] = 1;
        GET(uint32_t, packet, 4) = (page & 0x9ff) | 0xe1000200;
        a_prim(head, (uint32_t *)packet);
        packet += 8;
    }
    for (polys = GET(Node *, cam, 152); polys; polys = polys->next) {
        uint8_t *poly = polys->item;
        int words = ({
            register int w __asm__("$3") = poly[11];
            __asm__("" : "=r"(w) : "0"(w));
            w;
        });
        int32_t color = GET(int32_t, poly, 12);
        int op = (color >> 24) & 0xfd;
        int size = words + 1;
        if (packet + 40 > end) {
            packetOverflow = 1;
            break;
        }
        if ((words == 2 && op != 104) || (words == 3 && op != 64) || (words == 6 && op != 48) ||
            (words == 4 && op != 32 && op != 80) || !op || words <= 0 || (op & 128)) {
            lastMessage = badPacket;
            continue;
        }
        EGSMiscMemcpy(packet, poly + 8, size);
        if (GET(uint16_t, poly, 4) >= depth)
            GET(uint16_t, poly, 4) = depth - 1;
        a_prim(tables[tableIndex].org + GET(uint16_t, poly, 4), (uint32_t *)packet);
        packet += size * 4;
        if (color & 0x02000000) {
            int blend = GET(int16_t, poly, 6);
            if (blend == 4)
                continue;
            setPage(packet, 0, 1, ((blend & 3) << 5) | 256);
            a_prim(tables[tableIndex].org + GET(uint16_t, poly, 4), (uint32_t *)packet);
            packet += 8;
        }
    }
    GsOUT_PACKET_P = packet;
    return 0;
#undef GET
}
/* SF3 unit: egs_display_queue_interrupt | EGSDisplayQueueInterrupt */
#include "sf3/recovered.h"

/* EGSDisplayQueueInterrupt: SF2 prototype SYPHON.MAP name (prototype in recovered.h). Re-arms a
 * queued display interrupt with the same callback (and argument, unless the argument is the
 * 0x7FFFFFFF wildcard), otherwise takes a free slot from the 12-entry pool and queues it.
 * Pool/queue/reset-flag names are guesses. */
typedef struct {
    SfAddress callback;
    uint32_t count;
    uint32_t arg;
} DisplayInterrupt;

typedef struct InterruptNode {
    DisplayInterrupt *item;
    int32_t pad;
    struct InterruptNode *next;
} InterruptNode;

extern InterruptNode *gDisplayInterruptQueue;    /* guess (gp) */
extern uint8_t gDisplayInterruptPoolReset;       /* guess (gp) */
extern DisplayInterrupt gDisplayInterruptPool[]; /* guess, 12 entries */

void EGSDisplayQueueInterrupt(SfAddress callback, uint32_t first, uint32_t second)
{
    uint8_t any = second == 0x7FFFFFFF;
    InterruptNode *node = gDisplayInterruptQueue;
    DisplayInterrupt *slot;
    int i;

    if (gDisplayInterruptPoolReset) {
        for (i = 11 * sizeof(DisplayInterrupt); i >= 0; i -= sizeof(DisplayInterrupt))
            *(SfAddress *)((uint8_t *)gDisplayInterruptPool + i) = 0;
        gDisplayInterruptPoolReset = 0;
    }
    for (; node != NULL; node = node->next) {
        DisplayInterrupt *item = node->item;
        if (item->callback == callback && (any || item->arg == second)) {
            item->count = first;
            if (!any)
                return;
        }
    }
    if (first == 0)
        return;
    for (i = 0; i < 12; i++) {
        slot = &gDisplayInterruptPool[i];
        if (slot->callback == 0)
            break;
    }
    if (i < 12) {
        slot->callback = callback;
        slot->count = first;
        slot->arg = second;
        EGSListAdd((SfAddress *)&gDisplayInterruptQueue, (uint32_t)slot);
    }
}

/* SF3 unit: egs_display_check_interrupt_queue | EGSDisplayCheckInterruptQueue */
#include "sf3/recovered.h"

/* EGSDisplayCheckInterruptQueue: name from the SF2 prototype SYPHON.MAP (positional after
 * EGSDisplayQueueInterrupt). Counts queued display interrupts down (forced, or every frame while
 * the frame counter is running) and fires an entry's callback when its count reaches zero, unless
 * a level change happened inside a callback. Queue/counter global names are guesses. */
typedef struct {
    void (*callback)(int32_t);
    int32_t count;
    int32_t arg;
} DisplayInterrupt;

typedef struct InterruptNode {
    DisplayInterrupt *item;
    int32_t pad;
    struct InterruptNode *next;
} InterruptNode;

extern InterruptNode *gDisplayInterruptQueue;    /* guess (gp) */
extern int32_t gDisplayFrameCounter;             /* guess (gp) */
extern int32_t gSystemState[];
extern int32_t gLevelSerial[];                   /* guess */

void EGSDisplayCheckInterruptQueue(uint8_t force)
{
    InterruptNode *node = gDisplayInterruptQueue;
    InterruptNode *next;
    DisplayInterrupt *item;
    void (*callback)(int32_t);
    int32_t serial = gLevelSerial[0];
    int32_t count;

    if (gSystemState[0] == 9)
        return;
    while (node != NULL) {
        item = node->item;
        next = node->next;
        count = 666;
        if (item->arg == (int32_t)0xE0C00000 || (gDisplayFrameCounter != 0x7FFFFFFF && force))
            count = --item->count;
        if (count < 0) {
            item->callback = NULL;
            EGSListRemove((SfAddress *)&gDisplayInterruptQueue, (SfListNode *)node);
        } else if (count == 0) {
            callback = item->callback;
            item->callback = NULL;
            EGSListRemove((SfAddress *)&gDisplayInterruptQueue, (SfListNode *)node);
            if (gLevelSerial[0] == serial && callback != NULL)
                callback(item->arg);
        }
        node = next;
    }
}

/* SF3 unit: egs_display_setup_transform_local_to_screen | EGSDisplaySetupTransformLocalToScreen */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_setup_transform_local_to_screen.c; names from the SF2 SYPHON.MAP. */

void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, uint8_t *matrix)
{
    struct m32 { int w[8]; };
    struct mat { short m[3][3]; int t[3]; };
    extern void GsSetProjection(int);
    extern void GsSetView2(uint8_t *);
    extern void EGSDisplaySetupGTE(struct mat *);
    struct mat *m = (struct mat *)matrix;
    *(int *)(camera + 24) = 0;
    *(struct m32 *)(camera + 28) = **(struct m32 **)camera;
    GsSetProjection(*(unsigned short *)(camera + 4));
    GsSetView2(camera + 104);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
    EGSDisplaySetupGTE(m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
}

/* SF3 unit: egs_display_setup_transform_world_to_screen | EGSDisplaySetupTransformWorldToScreen */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_setup_transform_world_to_screen.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSDisplaySetupTransformWorldToScreen(char *camera)
{
    struct matrix32 { int w[8]; };
    extern void GsSetProjection(int);
    extern void GsSetView2(char *);
    extern char gEGSIdentityMatrix[];
    extern void EGSDisplaySetupGTE(char *);
    *(int *)(camera + 0x18) = 0;
    *(struct matrix32 *)(camera + 0x1c) = **(struct matrix32 **)camera;
    GsSetProjection(*(unsigned short *)(camera + 4));
    GsSetView2(camera + 0x68);
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
}

/* SF3 unit: egs_display_sort_screen_overlay | EGSDisplaySortScreenOverlay */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_sort_screen_overlay.c; names from the SF2 SYPHON.MAP. */

void EGSDisplaySortScreenOverlay(unsigned char *rgb, int abr, uint8_t *ot)
{
    struct tile { unsigned int tag_addr : 24; unsigned int len : 8; unsigned char r, g, b, code; short x, y, w, h; };
    struct drawmode { int tag; int code[2]; };
    extern uint8_t *GsOUT_PACKET_P;
    extern void SetDrawMode(struct drawmode *, int, int, int, int);
    struct tile t;
    struct drawmode dm;
    uint8_t *packet = GsOUT_PACKET_P;
    t.len = 3;
    t.code = 0x60;
    t.x = -208;
    t.y = -136;
    t.w = 416;
    t.h = 272;
    t.code |= 2;
    t.r = rgb[0];
    t.g = rgb[1];
    t.b = rgb[2];
    EGSMiscMemcpy(packet, &t, 4);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 16;
    SetDrawMode(&dm, 0, 1, GetTPage(2, abr, 0, 0) & 0xffff, 0);
    EGSMiscMemcpy(packet, &dm, 3);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 12;
    GsOUT_PACKET_P = packet;
}

/* SF3 unit: display_washout_brightness | EGSDisplaySetScreenWashOutBrightness */
#include "sf3/recovered.h"

void EGSDisplaySetScreenWashOutBrightness(uint8_t *display, uint8_t brightness)
{
    display[0x13c] = brightness;
}

/* SF3 unit: i_egs_display_sort_screen_wash_out | iEGSDisplaySortScreenWashOut */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_egsdisplay_sort_screen_wash_out.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iEGSDisplaySortScreenWashOut(unsigned char *camera, int arg)
{
    extern void *memset(void *, int, int);
    extern void EGSDisplaySortScreenOverlay(unsigned char *, int, int);
    unsigned char level = camera[0x13c];
    unsigned char color[4];
    if (level) {
        memset(color, 0, 4);
        color[0] = level;
        color[1] = level;
        color[2] = level;
        EGSDisplaySortScreenOverlay(color, 1, arg);
        camera[0x13c] = 0;
    }
}

/* SF3 unit: i_egs_display_sort_screen_ir_light | iEGSDisplaySortScreenIRLight */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_egsdisplay_sort_screen_irlight.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iEGSDisplaySortScreenIRLight(int unused, int arg)
{
    struct color4 { unsigned char c[4]; };
    extern struct color4 sf_ir_light_color_8011ed20;
    extern void EGSDisplaySortScreenOverlay(struct color4 *, int, int);
    struct color4 color = sf_ir_light_color_8011ed20;
    EGSDisplaySortScreenOverlay(&color, 1, arg);
}

/* SF3 unit: egs_display_sort_fog_scrim | EGSDisplaySortFogScrim */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_display_fog_scrim.c,
 * blob e73b3b9828ad4da1d548d6c5604c11950a47eabe.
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

extern uint32_t sf_fog_scrim_info_word;

void EGSDisplaySortFogScrim(int32_t x, int32_t z, int32_t overlayMode,
                          int32_t depth, uint8_t *ot, uint8_t useCameraHeight)
{
    typedef struct {
        int16_t m[3][3];
        int16_t pad;
        int32_t x, y, z;
    } Matrix;
    typedef struct {
        Matrix *view;
        uint16_t projection;
        uint8_t flags;
        uint8_t padding07[17];
        int32_t viewMode;
        Matrix viewMatrix;
        uint8_t padding3c[44];
        uint8_t sdkView[32];
    } Camera;
    typedef struct {
        int32_t x, z, pad08[2], depth, abr;
        uint8_t color[4];
        uint8_t pad1c[36];
        int32_t yOffset, yScale;
    } Scrim;
    typedef struct {
        uint8_t bytes[4];
    } ScrimColor;
    extern const Matrix gEGSIdentityMatrix;
    extern Camera cameras[] __asm__("gCameraArray");
    extern const uint8_t scrimCameraFlags[];
    extern const uint16_t scrimProjection[];
    extern uint8_t scrimViewSlot[];
    extern int32_t scrimViewMode[];
    extern Matrix scrimViewMatrix[];
    extern uint8_t packetSlot[] __asm__("GsOUT_PACKET_P");
    extern uint8_t scrimPacketOut[];
    extern void GsSetProjection(uint16_t);
    extern int32_t GsSetView2(void *);
    extern void EGSDisplaySetupGTE(Matrix *);
    extern void iegsDisplay_800213C8(Scrim *, uint32_t *);
    extern void SetDrawTPage(void *, int32_t, int32_t, int32_t);
    extern void addPacket(uint32_t *, void *) __asm__("sf_scrim_add_packet");
    extern void EGSDisplaySortScreenOverlay(unsigned char *, int32_t, uint8_t *);
    struct {
        Matrix matrix;
        int32_t x, y, z, pad3c;
        uint32_t drawPage[2];
        ScrimColor overlay;
        uint8_t pad4c[4];
        ScrimColor color;
    } tmp;
    register uint8_t *packet __asm__("$16");
    uint32_t *head;
    register int32_t infrared __asm__("$22");
    register int32_t scrimX __asm__("$17") = x;
    register int32_t scrimZ __asm__("$19") = z;
    register int32_t mode __asm__("$21") = overlayMode;
    register int32_t layer __asm__("$18") = depth;
    register uint8_t *orderingTable __asm__("$20") = ot;
    register int32_t unscaledHeight __asm__("$16") = (int32_t)useCameraHeight;
    register int32_t green __asm__("$4");
    register int32_t blue __asm__("$5");
    register int32_t brightest __asm__("$3");
    register int32_t cameraFlags __asm__("$2");
    register int32_t rawY __asm__("$2");
    register int32_t height __asm__("$4");
    register int32_t cameraZ __asm__("$3");
    register Matrix *basis __asm__("$4");
    Matrix *view;
    register Camera *camera __asm__("$4");
    register Matrix *cameraMatrix __asm__("$7");
    register Matrix *cameraView __asm__("$2");

    __asm__ ("" : "=r"(orderingTable), "=r"(unscaledHeight) : "0"(orderingTable), "1"(unscaledHeight) : "memory");
    __asm__ ("" : "=r"(scrimX), "=r"(scrimZ), "=r"(mode)
                : "0"(scrimX), "1"(scrimZ), "2"(mode));
    __asm__ ("" : "=r"(layer) : "0"(layer));
    tmp.matrix = gEGSIdentityMatrix;
    cameraFlags = scrimCameraFlags[2];
    __asm__ ("" : "=r"(cameraFlags) : "0"(cameraFlags));
    infrared = cameraFlags & 0x10;
    __asm__ ("" : "=r"(infrared) : "0"(infrared));
    GsSetProjection(scrimProjection[0]);
    camera = cameras;
    __asm__ ("" : "=r"(camera) : "0"(camera));
    cameraView = camera->view;
    __asm__ ("" : "=r"(cameraView) : "0"(cameraView));
    scrimViewMode[0] = 0;
    __asm__ ("" : : : "memory");
    cameraMatrix = scrimViewMatrix;
    __asm__ ("" : "=r"(cameraMatrix) : "0"(cameraMatrix));
    {
        uint32_t *from = (uint32_t *)cameraView;
        uint32_t *to = (uint32_t *)cameraMatrix;
        register uint32_t a __asm__("$3") = from[0];
        register uint32_t b __asm__("$5") = from[1];
        register uint32_t c __asm__("$6") = from[2];
        __asm__ ("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c));
        to[0] = a;
        to[1] = b;
        to[2] = c;
        __asm__ ("" : : : "memory");
        a = from[3];
        b = from[4];
        c = from[5];
        __asm__ ("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c));
        to[3] = a;
        to[4] = b;
        to[5] = c;
        __asm__ ("" : : : "memory");
        a = from[6];
        b = from[7];
        __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b));
        to[6] = a;
        to[7] = b;
    }
    __asm__ ("" : "=r"(camera) : "0"(camera) : "memory");
    GsSetView2(camera->sdkView);
    view = *(Matrix **)scrimViewSlot;
    tmp.x = view->x;
    rawY = view->y;
    __asm__ ("" : "=r"(rawY) : "0"(rawY));
    *(volatile int32_t *)&tmp.y = rawY;
    __asm__ ("" : : : "memory");
    cameraZ = view->z;
    __asm__ ("" : "=r"(cameraZ) : "0"(cameraZ));
    height = -rawY;
    __asm__ ("" : "=r"(cameraZ), "=r"(height) : "0"(cameraZ), "1"(height));
    tmp.y = height;
    tmp.z = cameraZ;
    if (!unscaledHeight) {
        register Scrim *heightParams __asm__("$3") = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(heightParams) : "0"(heightParams));
        rawY = (height * heightParams->yScale) / 4096;
        __asm__ ("" : "=r"(rawY) : "0"(rawY));
        *(volatile int32_t *)&tmp.y = rawY;
        __asm__ ("" : : : "memory");
        tmp.y = rawY + heightParams->yOffset;
    }
    {
        register int32_t y __asm__("$4") = *(volatile int32_t *)&tmp.y;
        register int32_t xPos __asm__("$3") = *(volatile int32_t *)&tmp.x;
        register int32_t zPos __asm__("$5") = *(volatile int32_t *)&tmp.z;
        register Scrim *current __asm__("$2") = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(y), "=r"(xPos), "=r"(zPos), "=r"(current)
                    : "0"(y), "1"(xPos), "2"(zPos), "3"(current));
        tmp.matrix.y = y;
        basis = &tmp.matrix;
        __asm__ ("" : "=r"(basis) : "0"(basis));
        tmp.matrix.x = xPos;
        tmp.matrix.z = zPos;
        current->x = scrimX;
        current->z = scrimZ;
        current->depth = layer;
    }
    {
        volatile uint16_t *rotation = (volatile uint16_t *)tmp.matrix.m;
        register int32_t a __asm__("$2") = rotation[1];
        register int32_t b __asm__("$3") = rotation[5];
        __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b));
        rotation[1] = -a;
        a = rotation[3];
        rotation[5] = -b;
        b = *(volatile int32_t *)&tmp.matrix.y;
        rotation[3] = -a;
        a = rotation[7];
        tmp.matrix.y = -b;
        tmp.matrix.m[2][1] = -a;
    }
    EGSDisplaySetupGTE(basis);
    layer *= sizeof(uint32_t);
    __asm__ ("" : "=r"(layer) : "0"(layer));
    {
        register uint32_t *targetHead __asm__("$5") = *(uint32_t **)(orderingTable + 4);
        __asm__ ("" : "=r"(targetHead) : "0"(targetHead));
        head = targetHead;
    }
    iegsDisplay_800213C8((Scrim *)sf_fog_scrim_info_word, (uint32_t *)((uint8_t *)head + layer));
    packet = *(uint8_t **)packetSlot;
    SetDrawTPage(tmp.drawPage, 0, 1, GetTPage(2, 1, 0, 0) & 0xffff);
    EGSMiscMemcpy(packet, tmp.drawPage, 2);
    {
        register uint8_t *currentPacket __asm__("$5") = packet;
        register uint32_t *targetHead __asm__("$4") = *(uint32_t **)(orderingTable + 4);
        __asm__ ("" : "=r"(currentPacket), "=r"(targetHead) : "0"(currentPacket), "1"(targetHead));
        packet += 8;
        addPacket((uint32_t *)((uint8_t *)targetHead + layer), currentPacket);
    }
    *(uint8_t **)scrimPacketOut = packet;
    if (mode != 4) {
        register Scrim *params __asm__("$2");
        register int32_t red __asm__("$2");
        memset(&tmp.color, 0, 4);
        *(volatile uint8_t *)&tmp.color.bytes[0] = 0;
        params = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(params) : "0"(params));
        green = params->color[1];
        blue = params->color[2];
        red = params->color[0];
        __asm__ ("" : "=r"(green), "=r"(blue), "=r"(red)
                    : "0"(green), "1"(blue), "2"(red));
        if (green < blue)
            green = blue;
        brightest = red;
        if (brightest < green)
            brightest = green;
        tmp.color.bytes[1] = brightest;
        *(volatile uint8_t *)&tmp.color.bytes[2] = 0;
        tmp.overlay = tmp.color;
        {
            uint8_t *rgb = (uint8_t *)&tmp.overlay;
            if (!infrared)
                rgb = ((Scrim *)*(volatile uint32_t *)&sf_fog_scrim_info_word)->color;
            params = (Scrim *)*(volatile uint32_t *)&sf_fog_scrim_info_word;
            __asm__ ("" : "=r"(params) : "0"(params));
            EGSDisplaySortScreenOverlay(rgb, params->abr, orderingTable);
        }
    }
}

/* SF3 unit: sf3_draw_object_table | sf_func_80014054 */
#include "sf3/main_names.h"
/* SF3 MAIN 0x80014054 (516 bytes). Walks the active object table, culls each nearby object against the view (skipping it
 * and clearing its model draw bits when it fails), submits the rest for drawing and returns the number of 40-byte
 * packets emitted. mode selects type-3 objects only, or everything except them. */
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned int uint32_t; typedef unsigned char uint8_t;
typedef struct { uint32_t flags; uint8_t p4[3]; uint8_t b7; } Model;
typedef struct { Model *m; uint8_t type; uint8_t p5; int16_t dist; uint8_t p8[8]; int32_t arg; uint32_t *p14; int32_t p18; uint32_t flags; } Obj;
typedef struct { int32_t a, b, c, d; } Pair;
typedef struct { int32_t a, b; int32_t *p; int32_t c, d, e; int32_t rest[4]; } Out;
extern uint8_t *GsOUT_PACKET_P;
extern uint32_t D_80122224;
extern uint32_t D_8012199C;
extern uint8_t D_80122374;
extern Obj D_801240A0[];
void func_800F3B10(void);
void func_800F3BB4(void);
void func_80013AF0(int32_t a);
void func_8009B56C(Pair *in, Out *out);
uint8_t func_8001896C(Out *out, int32_t a, int32_t b);
void func_8001FD38(Obj *o, int32_t a);
uint16_t DisplayDrawObjectTable(uint8_t mode, int32_t arg) {
    uint8_t *start = GsOUT_PACKET_P;
    Pair in;
    Out out;
    Obj *o;
    int32_t type;
    uint32_t i;
    int32_t f;

    out.p = &out.c;
    func_800F3B10();
    func_80013AF0(arg);
    for (i = 0; i < D_80122224; i++) {
        o = &D_801240A0[i];
        type = o->type;
        if (D_8012199C) break;
        if (type != 3 && (mode % 2)) continue;
        if ((mode == 0) & (type == 3)) continue;
        if (o->dist < 200 && !(o->flags & 0x80)) {
            f = 0;
            in.a = (int32_t)o->p14;
            in.b = o->p18;
            func_8009B56C(&in, &out);
            if (!(o->m->b7 & 8)) out.e = 3;
            if (*o->p14 & 0x200000) f = 1;
            if (!D_80122374 && !func_8001896C(&out, arg, f)) {
                o->m->flags &= 0xFFFFFF;
                continue;
            }
        }
        func_8001FD38(o, o->arg);
    }
    func_800F3BB4();
    return (uint32_t)(GsOUT_PACKET_P - start) / 40;
}
/* SF3 unit: egs_display_fog_sort | EGSDisplayFogSort */
/* EGSDisplayFogSort: name is a GUESS (SF3 routine between EGSDisplaySortFogScrim and FogFlashlightOff); it runs
 * the fog sort pass (iEGSDisplayFogSortPass @80014054, guessed name) for both passes and formats a debug string. */
#include <stdint.h>
extern uint8_t gCameraArray[];
extern int32_t gFogDebugEnable;
extern char gFogDebugText[8];
extern char gFogDebugFormat[8];
extern void iEGSDisplayFogSortPass(int pass, uint8_t *camera);
extern int sprintf(char *, const char *, ...);

void EGSDisplayFogSort(void)
{
    iEGSDisplayFogSortPass(1, gCameraArray);
    if (!(*(uint16_t *)(gCameraArray + 6) & 0x10)) {
        iEGSDisplayFogSortPass(0, gCameraArray);
    }
    if (gFogDebugEnable) {
        sprintf(gFogDebugText, gFogDebugFormat);
    }
}


/* SF3 unit: fog_flashlight_off | FogFlashlightOff */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_fog_flashlight_off.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void FogFlashlightOff(void)
{
    extern uint32_t gFogFlashlight[];
    extern uint32_t EGSDisplayFlashlightOff(uint32_t *light);
    EGSDisplayFlashlightOff(gFogFlashlight);
}

/* SF3 unit: egs_display_sort | EGSDisplaySort */
#include <stdint.h>
#include "sf3/scratchpad.h"

/* EGSDisplaySort 0x800142F4 (3,316 B). Name: SF2 prototype SYPHON.MAP name of the twin (SF2 retail 0x8001413C, 3,332 B, credited in
 * SF2 claude-match-main as sf2_egs_display_sort.c; REMAINING-US twin SF2 proto 0x80013F5C, probable 0.70); the existing SF3 name map in
 * config/shared_functions.json already gives "EGSDisplaySort": "0x800142F4". Same call sequence as SF2 (interrupt queue, work base,
 * flashlight list, texture animations, per-camera monitor lists / OT clear / projection / view / fog / ambient / iEGSDisplaySort /
 * wash-out / IR light, fog scrim with the random fog flashlight, scratchpad-stack EGSDisplayFogSort call, packet count, buffer swap,
 * IR image re-link, movie path, frame-rate VSync wait). SF3 differences: no gSysInfo test, two extra frame resets.
 * Written from the SF2 logic for SF3; the SF2 empty asm barrier is not used.
 * ORIGINAL INLINE ASM: the scratchpad stack switch around the EGSDisplayFogSort call (ENTER/LEAVE asm strings from sf3/scratchpad.h; the call
 * itself is C), words 0x80014CB4-0x80014CC4 and 0x80014CCC-0x80014CD4.
 * FORCED: 4 constructs (row forced_match; 3 added by the publisher in round 8 after removal tests, marked FORCED (publisher r8)): duplicate-alias local 'lv' for the IR image record (retail keeps a second copy of the
 * record pointer in s7 for the in-loop mark reload; without it 'movie' is not spilled and the routine is 3,264 B (local/r20/esn0.c); re-reading the record through
 * gImages[j] instead gives 3,324 B). */
typedef struct EsMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } EsMat;
typedef struct EsVec { int32_t x, y, z, pad; } EsVec;
typedef struct EsNode { void *data; void *prev; struct EsNode *next; } EsNode;
typedef struct EsFrame { EsMat matrix; } EsFrame;
typedef struct EsFl { uint8_t pad00[4]; uint32_t headFlag; EsFrame *frame; uint8_t pad0c[16]; int32_t color; EsMat ws; } EsFl;
typedef struct EsFLEntry { int32_t x, y, z; uint32_t angle; } EsFLEntry;
typedef struct EsCoord { int32_t flg; EsMat coord; } EsCoord;
typedef struct EsView { EsMat view; EsCoord *super; } EsView;
typedef struct EsMon { uint8_t pad00[6]; uint16_t projection; } EsMon;
typedef struct EsCam {
    EsFrame *frame;
    uint16_t projection;
    uint16_t flags;
    uint8_t pad08;
    uint8_t index;
    uint8_t pad0a[10];
    int32_t id;
    EsCoord coord;
    uint8_t pad3c[44];
    uint8_t view[36];
    void *anims;
    uint8_t pad90[12];
    uint8_t *refAnim;
    EsMon *monitor;
    uint8_t pada4[60];
    uint8_t ambient[3];
    uint8_t pade3[245];
    uint8_t *packetStart;
    uint8_t *packetEnd;
} EsCam;
typedef struct EsOT { int32_t length; uint32_t *org; uint8_t pad08[12]; } EsOT;
typedef struct EsImage { uint8_t pad00[4]; uint8_t *start; uint8_t *end; uint8_t pad0c[4]; uint8_t *mark; uint8_t pad14[44]; int32_t enabled; } EsImage;
typedef struct EsScrim { uint8_t pad00[20]; int32_t w14; uint8_t pad18[4]; int32_t w1c, w20, w24, w28, w2c, w30, w34, w38; } EsScrim;

extern EsCam gCameraArray[];
extern EsOT gOtbl[];
extern EsImage gImages[];
extern int32_t gImagePtr;
extern uint32_t *D_8010F0AC[];
extern uint8_t *gOutPacket[];
extern int16_t screenIndex, bufferIndex, tableIndex;
extern int32_t gDisplayFrameCounter;
extern int32_t D_801219C4;
extern int32_t D_80122224;
extern uint8_t lastMessage;
extern int32_t packetOverflow;
extern uint8_t D_801221FC;
extern int32_t D_80121ADC, D_80121AE0;
extern int32_t gSystemState;
extern EsNode *gFlashlightList;
extern int32_t D_80122230;
extern int16_t D_80122238;
extern EsFLEntry D_80124050[];
extern void *gTextureAnimationList;
extern int32_t D_80121A00;
extern EsMat cameraDefaultParameters, GsWSMATRIX;
extern EsView sf_view_801228E4;
extern EsCoord sf_view_flag_801235B0;
extern EsMat D_80123620;
extern uint16_t gCameraID;
extern int16_t gCurrentCamera;
extern void *contactList;
extern int32_t gFlashEffect, gTerrainFog, gTerrainFogEnable;
extern uint8_t D_80123744[];
extern uint8_t *GsOUT_PACKET_P;
extern int32_t gPacketAreaSize;
extern uint8_t reserveMore;
extern EsScrim *sf_fog_scrim_info_word;
extern uint8_t D_8012195C;
extern uint32_t gFogFlashlight[];
extern int16_t D_80121998;
extern int16_t gMaxPackets;
extern int16_t D_80121984;
extern int32_t D_80121A04;
extern int32_t dTicks;

extern void EGSDisplayCheckInterruptQueue(uint8_t run);
extern void GsSetWorkBase(uint8_t *p);
extern int32_t ratan2(int32_t, int32_t);
extern void EGSDisplayRunTextureAnimations(void);
extern void GsInitCoordinate2(void *parent, EsCoord *coord);
extern void EGSListFlush(void **list);
extern void *CreateMonitorAnimList(EsMon *monitor);
extern void GsSetView2(void *view);
extern void GsClearOt(int32_t, int32_t, EsOT *ot);
extern void GsSetProjection(int32_t h);
extern void GsSetLightMode(int32_t mode);
extern void GsSetFogParam(void *fog);
extern void EGSDisplaySetGTEAmbient(int32_t r, int32_t g, int32_t b);
extern void iEGSDisplaySort(EsCam *camera, uint8_t run, int32_t tick);
extern void iEGSDisplaySortScreenWashOut(EsCam *camera, EsOT *ot);
extern void iEGSDisplaySortScreenIRLight(EsCam *camera, EsOT *ot);
extern void EGSDisplaySortFogScrim(int32_t a, int32_t b, int32_t c, int32_t d, EsOT *ot, int32_t flag);
extern void EGSDisplayFlashlightInit(uint32_t *light);
extern void EGSDisplayFlashlightFrame(uint32_t *light, EsFrame *frame, int32_t z);
extern void EGSDisplayFlashlightParams(uint32_t *light, int32_t a, int32_t b, int32_t c);
extern void EGSDisplayFlashlightOn(uint32_t *light);
extern void FogFlashlightOff(void);
extern void EGSDisplayQueueInterrupt(void (*fn)(void), int32_t a, int32_t b);
extern void EGSDisplayFogSort(void);
extern int32_t VSync(int32_t mode);
extern int32_t DrawSync(int32_t mode);
extern int32_t rand(void);
extern void EGSDeviceRender(void);
extern void AddPrim(uint32_t *ot, uint8_t *p);
static inline int32_t EsPos(int32_t v)
{
    int32_t r;

    if (v > 0)
        r = v;
    else
        r = 0;
    return r;
}

int32_t EGSDisplaySort(uint8_t run, int32_t tick)
{
    EsVec fd;
    EsMat m;
    EsVec f1, c1, c2;
    uint8_t movie;
    EsNode *node;
    EsFl *fl;
    EsCam *camera;
    EsImage *img;
    int32_t i, j, n, angle, left;
    uint8_t *p;
    uint8_t *mark;
    uint32_t depth;
    int16_t t;

    gDisplayFrameCounter = tick;
    D_801219C4 = 0;
    D_80122224 = 0;
    lastMessage = 0;
    packetOverflow = 0;
    D_801221FC = run;
    movie = gCameraArray[0].flags & 2;
    D_80121ADC = D_80121AE0;
    if (!movie) {
        EGSDisplayCheckInterruptQueue(run);
        movie = gCameraArray[0].flags & 2;
    }
    GsSetWorkBase(gOutPacket[bufferIndex]);
    if (!movie) {
        node = gFlashlightList;
        D_80122230 = 0;
        D_80122238 = -1;
        for (; node != 0; node = node->next) {
            EsFLEntry *e;
            EsMat *mt;

            fl = node->data;
            {
                EsMat *mt = &fl->frame->matrix; /* FORCED (publisher r8): duplicate-alias local - shadows the outer mt with the same value; using the outer mt does not match */

                fd.x = mt->m[0][2];
                fd.y = mt->m[1][2];
                fd.z = mt->m[2][2];
            }
            fd.y = -fd.y;
            if (fl->headFlag & 1) {
                fd.x = -fd.x;
                fd.y = -fd.y;
                fd.z = -fd.z;
                D_80122238 = D_80122230;
            }
            angle = ratan2(fd.z, fd.x);
            e = D_80124050;
            n = D_80122230;
            e += n;
            mt = &fl->frame->matrix;
            e->x = mt->t[0];
            e->y = mt->t[1];
            D_80122230 = n + 1;
            e->z = mt->t[2];
            e->y = -e->y;
            {
                int32_t a = angle & 0xFFFF; /* FORCED (publisher r8): temporary + recomputed 'angle & 0xFFFF' in the else arm; using a there changes the size */

                /* FORCED (publisher r8): duplicate access form - stores through D_80124050[n] although e points at the same entry; e->angle changes the size */
                D_80124050[n].angle = (fl->color == 0xFF) ? a | 0x80000000 : angle & 0xFFFF;
            }
        }
        if (gTextureAnimationList != 0 && run)
            EGSDisplayRunTextureAnimations();
        if (D_80121A00) {
            sf_view_801228E4.view = cameraDefaultParameters;
            D_80121A00 = 0;
            GsInitCoordinate2(0, &sf_view_flag_801235B0);
            sf_view_801228E4.super = &sf_view_flag_801235B0;
        }
    }
    for (i = gCameraID - 1; i >= 0; i--) {
        camera = &gCameraArray[i];
        if (camera->id > 0) {
            if (camera->monitor && (camera->flags & 1)) {
                EGSListFlush(&camera->anims);
                if (gSystemState == 0 || gSystemState == 9)
                    camera->anims = CreateMonitorAnimList(camera->monitor);
            } else if (camera->flags & 0x200) {
                camera->anims = contactList;
            }
        }
        camera->packetStart = 0;
        tableIndex = bufferIndex + camera->index * 2;
        if (gOtbl[tableIndex].length == 0)
            continue;
        gCurrentCamera = i;
        if (!movie && gFlashlightList != 0) {
            for (node = gFlashlightList; node != 0; node = node->next) {
                EsFl *fl = node->data;

                m = fl->frame->matrix;
                if (fl->headFlag & 1) {
                    f1.x = m.m[0][0];
                    f1.y = m.m[1][0];
                    f1.z = m.m[2][0];
                    c1.x = m.m[0][1];
                    c1.y = m.m[1][1];
                    c1.z = m.m[2][1];
                    c2.x = m.m[0][2];
                    c2.y = m.m[1][2];
                    c2.z = m.m[2][2];
                    f1.x = -f1.x;
                    f1.y = -f1.y;
                    f1.z = -f1.z;
                    c2.x = -c2.x;
                    c2.y = -c2.y;
                    c2.z = -c2.z;
                    m.m[0][0] = f1.x;
                    m.m[1][0] = f1.y;
                    m.m[2][0] = f1.z;
                    m.m[0][1] = c1.x;
                    m.m[1][1] = c1.y;
                    m.m[2][1] = c1.z;
                    m.m[0][2] = c2.x;
                    m.m[1][2] = c2.y;
                    m.m[2][2] = c2.z;
                }
                sf_view_flag_801235B0.flg = 0;
                sf_view_flag_801235B0.coord = m;
                GsSetView2(&sf_view_801228E4);
                fl->ws = GsWSMATRIX;
            }
        }        if (!movie || (camera->flags & 4)) {
            if (camera->flags & 1)
                GsClearOt(0, 0, &gOtbl[tableIndex]);
            if (camera->id >= 0) {
                GsSetProjection(camera->monitor ? camera->monitor->projection : camera->projection);
                camera->coord.flg = 0;
                camera->coord.coord = camera->frame->matrix;
                GsSetView2(camera->view);
                if (gFlashlightList != 0 || gFlashEffect > 0 || (camera->flags & 0x10))
                    D_80123620 = GsWSMATRIX;
                gTerrainFogEnable = gTerrainFog;
                GsSetLightMode(1);
                GsSetFogParam(D_80123744);
            }
            EGSDisplaySetGTEAmbient(camera->ambient[0] * 16, camera->ambient[1] * 16, camera->ambient[2] * 16);
            if (camera->flags & 1) {
                camera->packetStart = GsOUT_PACKET_P;
                iEGSDisplaySort(camera, run, tick);
                iEGSDisplaySortScreenWashOut(camera, &gOtbl[tableIndex]);
                if (camera->flags & 0x10)
                    iEGSDisplaySortScreenIRLight(camera, &gOtbl[tableIndex]);
                camera->packetEnd = GsOUT_PACKET_P - 4;
            }
        }
    }
    left = gOutPacket[bufferIndex] + gPacketAreaSize - GsOUT_PACKET_P;
    if (!movie && gSystemState == 0 && left > 5200 && reserveMore) {
        uint8_t ir = gCameraArray[0].flags & 0x10;
        int32_t a;

        if (!ir || (a = sf_fog_scrim_info_word->w28) == 0)
            a = sf_fog_scrim_info_word->w24;
        EGSDisplaySortFogScrim(sf_fog_scrim_info_word->w1c, a, sf_fog_scrim_info_word->w14,
                               EsPos(sf_fog_scrim_info_word->w34), &gOtbl[tableIndex], 0);
        if (sf_fog_scrim_info_word->w2c && D_8012195C) {
            D_8012195C = 0;
            a = (ir && sf_fog_scrim_info_word->w30) ? sf_fog_scrim_info_word->w30 : sf_fog_scrim_info_word->w2c;
            EGSDisplaySortFogScrim(sf_fog_scrim_info_word->w20, a, 4,
                                   EsPos(sf_fog_scrim_info_word->w38), &gOtbl[tableIndex], 1);
            EGSDisplayFlashlightInit(gFogFlashlight);
            EGSDisplayFlashlightFrame(gFogFlashlight, gCameraArray[0].frame, 0);
            EGSDisplayFlashlightParams(gFogFlashlight, rand() % 30 + 60, 31, 31);
            EGSDisplayFlashlightOn(gFogFlashlight);
            EGSDisplayQueueInterrupt(FogFlashlightOff, rand() % 2 + 2, 0);
        }
    }
    if (gDisplayFrameCounter != 0x7FFFFFFF) {
#ifdef SF_PS1_MATCHING
        __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM); /* original inline asm: scratchpad stack switch */
#endif
        EGSDisplayFogSort();
#ifdef SF_PS1_MATCHING
        __asm__ volatile (SF_SCRATCHPAD_STACK_LEAVE_ASM); /* original inline asm: restore the saved SP */
#endif
    }
    D_80121998 = (GsOUT_PACKET_P - gOutPacket[bufferIndex]) / 40;
    t = screenIndex;
    screenIndex = bufferIndex;
    bufferIndex = t;
    if (!movie) {
        if (gOtbl[0].length != 0) {
            VSync(1);
            DrawSync(0);
            if (gCameraArray[0].flags & 0x10) {
                for (i = 1; i < 4; i++) {
                    j = (gImagePtr + i) % 5;
                    img = &gImages[j];
                    p = img->start;
                    if (img->enabled && p != 0 && p != img->end) {
                        EsImage *lv; /* FORCED: duplicate-alias local - second name for img (retail s7 copy used by the in-loop mark reload) */

                        mark = img->mark;
                        if ((int32_t)p < (int32_t)img->end) {
                            lv = img;
                            do {
                                int32_t d;

                                if (p == mark)
                                    mark = lv->mark;
                                d = ((int32_t *)p)[5] - i * 8;
                                depth = 4;
                                if ((int32_t)depth < d)
                                    depth = d;
                                ((uint32_t **)p)[1] = D_8010F0AC[i - 1];
                                if (depth < 0x1FFD)
                                    AddPrim(gOtbl[screenIndex].org + (depth >> 2), p);
                                p += 24;
                            } while ((int32_t)p < (int32_t)img->end);
                        }
                    }
                }
            }
        }
    }
    if (movie) {
        if (gCameraArray[0].refAnim) {
            *(int32_t *)(gCameraArray[0].refAnim + 40) = 0;
            gCameraArray[0].refAnim[10] &= ~2;
        }
        DrawSync(0);
        VSync(0);
        EGSDeviceRender();
        return 1;
    }
    if (!D_801221FC || (uint32_t)(gDisplayFrameCounter - 1) < 11) {
        VSync(2);
    } else {
        while (VSync(-1) < D_80121A04 + (run ? D_80121984 : 2)) {
        }
    }
    D_80121A04 = VSync(-1);
    if (D_80121998 <= gMaxPackets)
        EGSDeviceRender();
    else
        DrawSync(0);
    dTicks++;
    return 0;
}
/* SF3 unit: egs_display_flush | EGSDisplayFlush */
/* EGSDisplayFlush: name by position from the SF2 prototype SYPHON.MAP (EGSDisplaySort .. EGSDisplayFlush .. EGSDisplayDraw).
 * Waits for the GPU, resets it and clears/swaps both display buffers, then clears both ordering tables whose length
 * is 11 (gOtbl, SF2 map name). */
#include <stdint.h>
typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
extern GsOT gOtbl[2];
extern int DrawSync(int mode);
extern int ResetGraph(int mode);
extern void EGSDisplayClear(void);
extern void GsSwapDispBuff(void);
extern void GsClearOt(unsigned short offset, unsigned short point, GsOT *ot);

void EGSDisplayFlush(void)
{
    int i;

    DrawSync(0);
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    for (i = 0; i < 2; i++) {
        if (gOtbl[i].length == 11)
            GsClearOt(0, 0, &gOtbl[i]);
    }
    DrawSync(0);
}

/* SF3 unit: sf_func_800150a0 | sf_func_800150A0 */
#include "sf3/main_names.h"
/* sf_func_800150A0 (SF3 US 0x800150A0, 524 bytes; no SF1/SF2 name found - address name).
 * Flash-box helper: takes the current display area D_80121A14, clamps the two signed sizes at D_80121E68[1]/[2]
 * to >= 0 and to at most 80 x 40, centres a (2*w) x (2*h) rectangle on the 384 x 240 screen (moved to the other
 * buffer half when D_80121A10 == 0), clears it, installs it as the draw area on both display buffers' OTs
 * (DrawOTag + DrawSync each), and on frames 8..15 of every 16 draws a small 4x4 red TILE (code 0x60) at (-2,-2).
 * Fresh SF3 C (claude match-main round 24). Names of locals and structs are guesses.
 * FORCED MATCH (5 constructs, marked FORCED below and listed in the manifest row's forced_match):
 * empty asm barrier on x after 'x = w' (cse must not treat x as w, or w * 2 is reused from x << 1),
 * empty asm barrier on h after 'y = h' (same for h * 2; it also moves global-alloc priority so h gets a1),
 * x reused as the copy for the y minimum ('x = y', retail 'move v1,a2'), x copied from w only to be overwritten
 * by x << 1, and a register hint on x ($3). Natural best: 508 bytes (r22 ea1), not matching. */
#include "sf3/recovered.h"

typedef struct { uint32_t tag; uint32_t code[2]; } SfDrArea;
typedef struct { uint32_t tag; uint8_t r0, g0, b0, code; int16_t x0, y0, w, h; } SfTile;
typedef struct { uint32_t pad0; uint32_t *ot; } SfDispBuf;

void DisplayDrawFlashBox(void)
{
    extern SfDispBuf *D_80121A08, *D_80121A0C;
    extern int32_t D_80121A10;
    extern SfRectangleView D_80121A14;
    extern int16_t D_80121E68[];
    extern int32_t gDisplayFrameCounter;
    extern void EGSDisplayPatchOTPrimitives(uint32_t *ot);
    extern void SetDrawArea(SfDrArea *p, SfRectangleView *r);
    extern void DrawOTag(void *ot);
    extern void DrawPrim(void *p);
    SfDrArea area0;
    SfDrArea area1;
    SfRectangleView rect;
    SfTile tile;
    SfDispBuf *buf;
    uint32_t *ot;
    register int32_t x asm("$3"); /* FORCED: register hint (x keeps v1 against y) */
    int32_t y, w, h;

    rect = D_80121A14;
    buf = D_80121A08;
    ot = buf->ot + 400;
    x = D_80121E68[1];
    if (x < 0)
        x = 0;
    y = D_80121E68[2];
    if (y < 0)
        y = 0;
    *((uint8_t *)&tile.tag + 3) = 3;
    tile.code = 0x60;
    tile.r0 = 100;
    tile.g0 = 0;
    tile.b0 = 0;
    tile.x0 = -2;
    tile.y0 = -2;
    tile.w = 4;
    tile.h = 4;
    w = 80;
    if (x < 80)
        w = x;
    x = y; /* FORCED: x reused as the copy the y minimum is taken on (retail 'move v1,a2') */
    h = 40;
    if (x < 40)
        h = x;
    x = w; /* FORCED: copy made only to be overwritten by x << 1 below */
    __asm__("" : "=r"(x) : "0"(x)); /* FORCED: empty asm barrier - w * 2 is recomputed, not taken from x */
    if (x != 0) {
        y = h;
        __asm__("" : "=r"(h) : "0"(h)); /* FORCED: empty asm barrier - h * 2 recomputed; h outranks y (a1) */
        if (y != 0) {
            x <<= 1;
            rect.x = (384 - x) >> 1;
            rect.y = (240 - y * 2) >> 1;
            rect.width = w * 2;
            rect.height = h * 2;
            EGSDisplayPatchOTPrimitives(ot);
            if (D_80121A10 == 0)
                rect.y += 240;
            ClearImage(&rect, 0, 0, 0);
            SetDrawArea(&area0, &rect);
            SetDrawArea(&area1, &rect);
            DrawSync(0);
            /* FORCED (publisher r10): buf->ot + 400 re-derived while ot holds it; AddPrim(ot, ..) / DrawOTag(ot) is not exact. */
            AddPrim(buf->ot + 400, (uint32_t *)&area0);
            DrawOTag(buf->ot + 400);
            DrawSync(0);
            AddPrim(D_80121A0C->ot + 1, (uint32_t *)&area1);
            DrawOTag(D_80121A0C->ot + 1);
            DrawSync(0);
            if ((gDisplayFrameCounter & 15) >= 8)
                DrawPrim(&tile);
            DrawSync(0);
        }
    }
}
/* SF3 unit: egs_display_draw | EGSDisplayDraw */
#include "sf3/main_names.h"
#include <stdint.h>

/* EGSDisplayDraw 0x800152AC (1,488 B; SF2 name of the twin SF2 0x80014EF8, shape 0.945). Per-frame display draw: optional
 * scope-window pass (0x800150A0), ResetGraph/DrawSync, buffer swap (protected call unless direct swap), display mask,
 * movie fast path, then for each of 5 layers and each camera: ordering-table/centre selection, rect re-basing to the
 * display half, draw area/offset packets, first-camera clear (infrared colour when flag 0x10 and mode 2), box fill
 * (flag 8) or rect clear, and GsDrawOt unless flag 0x800 (SF3 addition, as are the D_80121A08/0C/10 stores).
 * Written as fresh C (SF2's source is heavily forced: volatile fields, 77 asm lines; none of that is used here).
 * FORCED: 1 construct (owner rules 2026-12-13, last resort; row "forced_match"): one volatile empty asm memory barrier
 * between the ordering-table length load and the camera rect load (retail loads the rect after the length; gcc's
 * first scheduling pass hoists it to the top of the block and the rect then takes a1 instead of a0, 33 words).
 * Natural attempts: ~25 compiles (declaration/assignment orders, split tests, typing, volatile field, length local).
 * Best natural: 33 words (local/r15/dk1p.c), body otherwise exact. */
typedef struct SfDrawRect { int16_t x, y, w, h; } SfDrawRect;
typedef struct SfDrawPair { int16_t x, y; } SfDrawPair;
typedef struct SfDrawOt { uint32_t length; uint32_t *org; uint32_t offset, point, tag; } SfDrawOt;
typedef struct SfDrawPacket { uint32_t words[3]; } SfDrawPacket;
typedef struct SfDrawFill { uint32_t tag; SfDrawRect rect; uint8_t r, g, b, pad; } SfDrawFill;
typedef struct SfDrawCamera {
    uint8_t pad00[6];
    uint16_t flags;
    uint8_t layer;
    uint8_t buffer;
    uint16_t pad0a;
    SfDrawRect *rect;
    uint8_t color[3];
    uint8_t pad13[141];
    int32_t clear;
    uint8_t pad_a4[316];
} SfDrawCamera;

extern int32_t gDisplayFrameCounter;
extern uint16_t gDrawCameraCount;
extern uint16_t screenIndex;
extern uint8_t gDrawDirectSwap;
extern int32_t gInfraredMode;
extern uint8_t gInfraredColor[3];
extern SfDrawPair POSITION;
extern SfDrawCamera gCameraArray[];
extern SfDrawOt gOtbl[];
extern SfDrawPair gDrawCenters[];
extern SfDrawPacket gDrawAreaPackets[], gDrawOffsetPackets[];
extern SfDrawOt *D_80121A08, *D_80121A0C;
extern int32_t D_80121A10;
extern void DrawSync(int32_t);
extern void DisplayDrawFlashBox(void);
extern void ResetGraph(int32_t);
extern void GsSwapDispBuff(void);
extern void PlayerExitSniperMode(void);
extern void EGSDeviceProtectedCall(void (*)(void), int32_t, void (*)(void), int32_t);
extern void EGSDeviceGraphicsGetResolution(uint16_t *, uint16_t *);
extern void SetDispMask(int32_t);
extern int32_t MoviePlayNextFrame(void);
extern void GsDrawOt(SfDrawOt *);
extern void GetDispEnv(void *);
extern void SetDrawArea(SfDrawPacket *, SfDrawRect *);
extern void SetDrawOffset(SfDrawPacket *, SfDrawPair *);
extern void AddPrim(void *, void *);
extern void ClearImage(SfDrawRect *, int32_t, int32_t, int32_t);
extern void GsSortBoxFill(SfDrawFill *, SfDrawOt *, uint16_t);

int32_t EGSDisplayDraw(void)
{
    struct {
        uint16_t w, h;
        uint32_t pad04;
        SfDrawRect disp;
        uint8_t pad10[16];
        SfDrawRect clearRect;
        SfDrawFill fill;
        uint8_t pad38[16];
    } frame;
    SfDrawRect *clearPtr;
    int32_t i;
    int32_t layer;
    uint8_t cleared;

    if (gDisplayFrameCounter > 0 && gDisplayFrameCounter != 0x7FFFFFFF && (gCameraArray[0].flags & 0x20)) {
        DrawSync(0);
        DisplayDrawFlashBox();
    }
    ResetGraph(1);
    DrawSync(0);
    if (!gDrawDirectSwap)
        EGSDeviceProtectedCall(GsSwapDispBuff, 3, PlayerExitSniperMode, 0);
    else
        GsSwapDispBuff();
    EGSDeviceGraphicsGetResolution(&frame.w, &frame.h);
    SetDispMask(gDisplayFrameCounter >= 8);
    cleared = 0;
    if (gCameraArray[0].flags & 2) {
        int32_t status = MoviePlayNextFrame();
        if (status)
            return status;
        for (i = 0; i < gDrawCameraCount; i++) {
            if (gCameraArray[i].flags & 4)
                GsDrawOt(&gOtbl[(int16_t)(screenIndex + i * 2)]);
        }
        return 0;
    }
    GetDispEnv(&frame.disp);
    layer = 0;
    clearPtr = &frame.clearRect;
    D_80121A08 = &gOtbl[(int16_t)screenIndex];
    D_80121A0C = &gOtbl[(int16_t)screenIndex + 2];
    do {
        for (i = 0; i < gDrawCameraCount; i++) {
            SfDrawCamera *camera = &gCameraArray[i];
            uint16_t buf = screenIndex + camera->buffer * 2;
            SfDrawOt *order = &gOtbl[(int16_t)buf];
            SfDrawPair *center = &gDrawCenters[(int16_t)buf];
            SfDrawRect *rect;
            uint32_t len;
            SfDrawPacket *area;
            SfDrawPacket *offs;
            len = order->length;
            __asm__ volatile("" : : : "memory"); /* FORCED: scheduling barrier (rect load after the length load) */
            rect = camera->rect;
            if (!len || camera->layer != layer || !rect->w || !rect->h)
                continue;
            D_80121A10 = frame.disp.y;
            if (!frame.disp.y) {
                if (rect->y < 240)
                    rect->y += 240;
            } else {
                if (rect->y >= 240)
                    rect->y -= 240;
            }
            if (!(camera->flags & 1))
                continue;
            center->x = rect->x + (rect->w >> 1);
            center->y = rect->y + (rect->h >> 1);
            area = &gDrawAreaPackets[(int16_t)buf];
            SetDrawArea(area, camera->rect);
            AddPrim((uint8_t *)order->org + ((4 << order->length) - 4), area);
            offs = &gDrawOffsetPackets[(int16_t)buf];
            SetDrawOffset(offs, center);
            AddPrim((uint8_t *)order->org + ((4 << order->length) - 4), offs);
            if (!cleared) {
                frame.clearRect = *camera->rect;
                if (frame.clearRect.h != 240) {
                    frame.clearRect.h = 240;
                    frame.clearRect.y = frame.clearRect.y >= 240 ? 240 : 0;
                }
                if (frame.clearRect.w != 384) {
                    frame.clearRect.w = 384;
                    frame.clearRect.x = 0;
                }
                if ((camera->flags & 0x10) && gInfraredMode == 2)
                    ClearImage(clearPtr, gInfraredColor[0], gInfraredColor[1], gInfraredColor[2]);
                else
                    ClearImage(&frame.clearRect, camera->color[0], camera->color[1], camera->color[2]);
                cleared = 1;
            } else if (camera->flags & 8) {
                frame.fill.tag = 0;
                frame.fill.rect.x = camera->rect->x - POSITION.x;
                rect = camera->rect;
                if (rect->y >= 240)
                    rect->y -= 240;
                frame.fill.rect.y = camera->rect->y - POSITION.y;
                frame.fill.rect.w = camera->rect->w;
                frame.fill.rect.h = camera->rect->h;
                frame.fill.r = camera->color[0];
                frame.fill.g = camera->color[1];
                frame.fill.b = camera->color[2];
                GsSortBoxFill(&frame.fill, order, (1 << order->length) - 2);
            } else if (camera->clear) {
                ClearImage(camera->rect, 0, 0, 0);
            }
            if (!(camera->flags & 0x800))
                GsDrawOt(order);
        }
    } while (++layer < 5);
    return 0;
}
/* SF3 unit: egs_display_projection_angle_to_distance | EGSDisplayProjectionAngleToDistance */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_projection_angle_to_distance.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

uint32_t EGSDisplayProjectionAngleToDistance(int angle, int *distance)
{
    uint16_t width, height;
    int32_t tangent;
    uint32_t error;
    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution(&width, &height);
    if ((error = EGSMath_ValueTan(angle / 2, &tangent)) != 0)
        return error;
    *distance = EGSMathFIXDiv((short)width / 2, tangent);
    return 0;
}

/* SF3 unit: egs_camera_set_projection_angle | EGSCameraSetProjectionAngle */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egscamera_set_projection_angle.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSCameraSetProjectionAngle(char *camera, int angle)
{
    extern int EGSDisplayProjectionAngleToDistance(int, int *);
    int distance;
    int error;
    if ((error = EGSDisplayProjectionAngleToDistance(angle, &distance)) != 0)
        return error;
    *(short *)(camera + 4) = distance;
    return 0;
}

/* SF3 unit: egs_display_movie_malloc | EGSDisplayMovieMalloc */
/* EGSDisplayMovieMalloc: name from the SF2 prototype SYPHON.MAP. Hands the movie player the packet area: with a
 * buffer it moves the packet area behind buffer+size (8-byte aligned), halves what is left, saves the previous area
 * settings and returns the new half size (printing a warning when the area is too small); with NULL it restores
 * the saved settings (returns 1, or 0 when nothing was saved). The saved-copy globals and the message are GUESSES;
 * the other packet-area names follow EGSDisplayPacketAreaMalloc. */
#include <stdint.h>

extern int32_t sf3_packet_area_word0;
extern uint8_t *sf3_packet_area_base;
extern uint8_t *sf3_packet_area_current;
extern uint8_t *sf3_packet_area_saved_base;
extern uint8_t *sf3_packet_area_saved_current;
extern int32_t sf3_packet_area_saved_word0;
extern char sf3_movie_malloc_message[];
extern int printf(const char *fmt, ...);

int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size)
{
    uint8_t *start = (uint8_t *)(((uint32_t)(buffer + size) + 7) & ~7);
    uint8_t *end = sf3_packet_area_current + sf3_packet_area_word0 + 16376;
    uint32_t half = (uint32_t)(end - start - 8) >> 1;
    uint8_t *oldBase;
    uint8_t *oldCurrent;
    int32_t oldWord0;

    if (buffer == 0) {
        if (sf3_packet_area_saved_word0 == 0) {
            return 0;
        }
        sf3_packet_area_word0 = sf3_packet_area_saved_word0;
        sf3_packet_area_saved_word0 = 0;
        sf3_packet_area_base = sf3_packet_area_saved_base;
        sf3_packet_area_current = sf3_packet_area_saved_current;
        return 1;
    }
    if (end < start) {
        printf(sf3_movie_malloc_message);
    }
    oldBase = sf3_packet_area_base;
    oldWord0 = sf3_packet_area_word0;
    oldCurrent = sf3_packet_area_current;
    sf3_packet_area_word0 = half;
    sf3_packet_area_base = start;
    sf3_packet_area_current = (uint8_t *)((uint32_t)(start + half + 3) & ~3);
    sf3_packet_area_saved_base = oldBase;
    sf3_packet_area_saved_current = oldCurrent;
    sf3_packet_area_saved_word0 = oldWord0;
    return half;
}
/* SF3 unit: egsdisplay_camera_malloc | EGSDisplayCameraMalloc */
#include "sf2/recovered.h"

int32_t EGSDisplayCameraMalloc(uint8_t *camera, int32_t packet_size)
{
    typedef struct { uint32_t length; SfAddress org; uint32_t offset, point; SfAddress tag; } GsOT;
    extern GsOT gOtblList[] __asm__("gOtbl");
    extern void GsClearOt(uint16_t offset, uint16_t point, GsOT *ot);
    extern uint8_t gINTRFACEHog[];
    extern uint8_t *gOutPacket[2];
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern uint8_t *gInitHeap;
    int32_t ot = camera[9] * 2;
    int32_t bits = camera[10];
    int32_t size = 0;
    int32_t i;

    if (gOtblList[ot].length)
        return 0;
    if (packet_size < 0) {
        int32_t limit = bits;
        int32_t max = 5;
        if (limit > max)
            limit = max;
        bits = limit;
    }
    for (i = ot; i < ot + 2; i++) {
        gOtblList[i].length = bits;
        size = 4 << bits;
        gOtblList[i].org = EGSMemMalloc(size);
        GsClearOt(0, 0, &gOtblList[i]);
    }
    if (packet_size > 0) {
        int32_t bytes = packet_size << 6;
        gOutPacket[1] = gINTRFACEHog;
        gOutPacket[0] = gINTRFACEHog + bytes;
        gPacketAreaSize = bytes;
        gPacketAreaSafeSize = bytes;
        gInitHeap = gOutPacket[0] + bytes;
    }
    return size * 2;
}



/* SF3 unit: egs_display_malloc | EGSDisplayMalloc */
#include <stdint.h>

/* EGSDisplayMalloc: SF2 prototype SYPHON.MAP name (SF3 0x80015B88 precedes EGSDisplayPacketAreaMalloc
 * as in SF2, 312 vs 308 bytes). Allocates the display heap: the sort-info block (36 bytes per HMD
 * vertex triplet slot), each camera's OT/packet areas (plus the HMD OT for the last camera unless
 * split), then splits what is left of total into the two packet buffers and derives gMaxPackets.
 * Global names are the SF2 MAP names at the same gp/text slots (gSortInfo lives in .text). */
extern int16_t gHMDVertTriplets;
extern int32_t gInitHeap;
extern uint16_t gCameraID;
extern int32_t gPacketAreaSize;
extern int32_t gPacketAreaSafeSize;
extern int32_t sf3_packet_area_reserved;
extern uint8_t *gOutPacket[2];
extern int16_t gMaxPackets;
extern void *gSortInfo[];
extern uint8_t gCameraArray[];
extern void *EGSMemMalloc(int size);
extern int HMDInitOT(void);
extern int EGSDisplayCameraMalloc(uint8_t *camera, int packetSize);

int EGSDisplayMalloc(int total, uint8_t split)
{
    int size;
    int i;
    int n;
    int rem;

    gInitHeap = 0;
    size = (gHMDVertTriplets + 4) * 36;
    gSortInfo[0] = EGSMemMalloc(size);
    for (i = 0; i < gCameraID; i++) {
        if (!split && i == gCameraID - 1)
            size += HMDInitOT();
        size += EGSDisplayCameraMalloc(gCameraArray + i * 480, -(split != 0));
    }
    rem = total - size - 2048;
    n = (rem >> 1) / 40;
    gPacketAreaSize = (rem >> 1) & ~7;
    gPacketAreaSafeSize = gPacketAreaSize;
    sf3_packet_area_reserved = 0;
    gOutPacket[1] = EGSMemMalloc(-gPacketAreaSize);
    gOutPacket[0] = EGSMemMalloc(-gPacketAreaSize);
    gMaxPackets = n;
    return n;
}

/* SF3 unit: egs_display_packet_area_malloc | EGSDisplayPacketAreaMalloc */
/* EGSDisplayPacketAreaMalloc: name by position from the SF2 prototype SYPHON.MAP (precedes EGSDisplayPacketAreaFree);
 * packet-area globals keep the existing SF3 guessed names. Returns a cleared block carved from the area. */
#include <stdint.h>
extern int32_t sf3_packet_area_word0;
extern int32_t sf3_packet_area_word1;
extern int32_t sf3_packet_area_reserved;
extern uint8_t *sf3_packet_area_base;
extern uint8_t *sf3_packet_area_current;
extern int DrawSync(int mode);

void *EGSDisplayPacketAreaMalloc(int32_t size)
{
    int32_t half;
    int32_t *p;
    int32_t *q;
    int32_t i;

    DrawSync(0);
    size = (size + 8) & ~7;
    half = size >> 1;
    sf3_packet_area_reserved = half;
    sf3_packet_area_word0 -= half;
    sf3_packet_area_word1 -= half;
    sf3_packet_area_current = sf3_packet_area_base + sf3_packet_area_word0;
    p = (int32_t *)(sf3_packet_area_current + sf3_packet_area_word0);
    q = p;
    for (i = 0; i < size >> 2; i++)
        *q++ = 0;
    return p;
}



/* SF3 unit: display_packet_area_free | EGSDisplayPacketAreaFree */
#include "sf3/recovered.h"

void EGSDisplayPacketAreaFree(void)
{
    uint32_t size = sf3_packet_area_reserved;

    if (size) {
        sf3_packet_area_reserved = 0;
        sf3_packet_area_word0 += size;
        sf3_packet_area_word1 += size;
        sf3_packet_area_current =
            sf3_packet_area_base + sf3_packet_area_word0;
        DrawSync(0);
        if (sf3_stream_state[0] == 4)
            SysStatePush(6);
    }
}

/* SF3 unit: egs_camera_create_retail | EGSCameraCreateRetail */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_egs_camera_create.c
 * (blob bafa26fee5c9be8db53f279b83ae3a98699d04ea).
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

int32_t EGSCameraCreateRetail(const SfFrame *relative, const uint32_t *offset, uint32_t field,
                              uint32_t owner, uint16_t options, uint8_t mode,
                              uint32_t unused, void **output)
{
    typedef struct { uint32_t words[8]; } CameraParameters;
    extern const CameraParameters cameraDefaultParameters;
    extern int32_t EGSFrameCreate(void **frame, int32_t index);
    extern uint16_t gCameraID;
    uint32_t position[4];
    register const SfFrame *relativeFrame __asm__("$22") = relative;
    register const uint32_t *incomingOffset __asm__("$5") = offset;
    register uint32_t incomingField __asm__("$6") = field;
    register uint32_t incomingOwner __asm__("$7") = owner;
    register const uint32_t *delta __asm__("$18");
    register uint32_t fieldValue __asm__("$19");
    register uint32_t ownerValue __asm__("$20");
    register uint32_t optionValue __asm__("$21");
    register uint32_t modeValue __asm__("$23");
    void **result;
    register int32_t index __asm__("$16");
    register uint8_t *camera __asm__("$17");
    register uint32_t oldId __asm__("$3");
    register uint32_t nextId __asm__("$2");
    register int32_t signedId __asm__("$5");
    register int32_t byteOffset __asm__("$2");
    register uint8_t *cameraBase __asm__("$3");
    register int32_t success __asm__("$2");
    int32_t error;
    uint8_t *transform;

    (void)unused;
    __asm__ ("" : "=r"(relativeFrame) : "0"(relativeFrame));
    result = *(void **volatile *)&output;
    __asm__ ("" : "=r"(result) : "0"(result));
    optionValue = options;
    __asm__ ("" : "=r"(optionValue) : "0"(optionValue));
    oldId = gCameraID;
    __asm__ ("" : "=r"(oldId) : "0"(oldId), "r"(optionValue));
    modeValue = mode;
    __asm__ ("" : "=r"(modeValue) : "0"(modeValue), "r"(oldId));
    __asm__ ("" : "=r"(incomingOffset), "=r"(incomingOwner), "=r"(incomingField)
                : "0"(incomingOffset), "1"(incomingOwner), "2"(incomingField), "r"(modeValue));
    delta = incomingOffset;
    __asm__ ("" : "=r"(delta) : "0"(delta));
    ownerValue = incomingOwner;
    __asm__ ("" : "=r"(ownerValue) : "0"(ownerValue));
    fieldValue = incomingField;
    __asm__ ("" : "=r"(fieldValue) : "0"(fieldValue));
    __asm__ volatile ("" : "=r"(oldId) : "0"(oldId), "r"(delta), "r"(ownerValue), "r"(fieldValue));
    nextId = oldId + 1;
    index = oldId;
    __asm__ ("" : "=r"(nextId), "=r"(index) : "0"(nextId), "1"(index));
    gCameraID = nextId;
    __asm__ ("" : "=r"(index) : "0"(index) : "memory");
    byteOffset = (uint32_t)index << 16;
    __asm__ ("" : "=r"(byteOffset) : "0"(byteOffset));
    signedId = byteOffset >> 16;
    __asm__ ("" : "=r"(signedId) : "0"(signedId));
    byteOffset = signedId * 480;
    __asm__ ("" : "=r"(byteOffset) : "0"(byteOffset));
    cameraBase = (uint8_t *)gCameraArray;
    __asm__ ("" : "=r"(cameraBase), "=r"(byteOffset) : "0"(cameraBase), "1"(byteOffset));
    camera = (uint8_t *)((uint32_t)byteOffset + (uintptr_t)cameraBase);
    __asm__ ("" : "=r"(camera) : "0"(camera));
    error = EGSFrameCreate((void **)camera, signedId);
    if (error != 0)
        return error;

    *(uint32_t *)(camera + 0x14) = (uint32_t)-1;
    *(uint16_t *)(camera + 4) = fieldValue;
    camera[8] = optionValue;
    *(uint32_t *)(camera + 0xc) = ownerValue;
    camera[9] = index;
    camera[0xa] = modeValue;
    *(uint16_t *)(camera + 6) = 0;
    *(uint32_t *)(camera + 0x8c) = 0;
    *(uint32_t *)(camera + 0x90) = 0;
    *(uint32_t *)(camera + 0x94) = 0;
    *(uint32_t *)(camera + 0x98) = 0;
    *(uint32_t *)(camera + 0x9c) = 0;
    *(uint32_t *)(camera + 0xa0) = 0;
    camera[0x12] = 0;
    camera[0x11] = 0;
    camera[0x10] = 0;
    camera[0xf0] = 0;
    camera[0xe0] = 128;
    camera[0xe1] = 128;
    camera[0xe2] = 128;
    *(CameraParameters *)(camera + 0x68) = cameraDefaultParameters;
    transform = camera + 0x18;
    GsInitCoordinate2(0, (SfAddress)(uintptr_t)transform);
    {
        register const SfFrame *baseFrame __asm__("$5") = relativeFrame;
        register SfFrame *cameraFrame __asm__("$4") = *(SfFrame **)camera;
        __asm__ ("" : "=r"(baseFrame), "=r"(cameraFrame) : "0"(baseFrame), "1"(cameraFrame));
        *(uint8_t **)(camera + 0x88) = transform;
        EGSFrameGetPosition(cameraFrame, baseFrame, position);
    }
    {
        register uint32_t component __asm__("$2");
        register uint32_t adjustment __asm__("$3");
        register const SfFrame *baseFrame __asm__("$5");
        component = position[0];
        adjustment = delta[0];
        __asm__ ("" : "=r"(component), "=r"(adjustment) : "0"(component), "1"(adjustment) : "memory");
        position[0] = component + adjustment;
        __asm__ ("" : : : "memory");
        component = position[1];
        adjustment = delta[1];
        __asm__ ("" : "=r"(component), "=r"(adjustment) : "0"(component), "1"(adjustment) : "memory");
        position[1] = component + adjustment;
        __asm__ ("" : : : "memory");
        component = position[2];
        adjustment = delta[2];
        __asm__ ("" : "=r"(component), "=r"(adjustment)
                    : "0"(component), "1"(adjustment) : "memory");
        baseFrame = relativeFrame;
        __asm__ ("" : "=r"(baseFrame) : "0"(baseFrame));
        position[2] = component + adjustment;
        EGSFrameSetPosition(*(SfFrame **)camera, baseFrame, position);
    }
    {
        register uint32_t maskedMode __asm__("$3") = modeValue & 0xff;
        __asm__ ("" : "=r"(maskedMode) : "0"(maskedMode));
        *result = camera;
        if (maskedMode == 11)
            *(uint32_t *)(camera + 0xf4) = EGSMemMalloc(7200);
        else
            *(uint32_t *)(camera + 0xf4) = 0;
    }
    {
        register int32_t sentinel __asm__("$3");
        __asm__ volatile ("" : : : "memory");
        success = 0;
        __asm__ volatile ("" : "=r"(success) : "0"(success));
        sentinel = -1;
        __asm__ volatile ("" : "=r"(sentinel) : "0"(sentinel));
        *(uint16_t *)(camera + 0x1a0) = sentinel;
    }
    *(uint32_t *)(camera + 0x1a4) = 0;
    *(uint16_t *)(camera + 0x1bc) = 0;
    *(uint32_t *)(camera + 0x1d0) = 0;
    camera[0x13c] = 0;
    *(uint32_t *)(camera + 0x1d4) = 0;
    return success;
}

/* SF3 unit: egs_display_transform_world_point_to_screen | EGSDisplayTransformWorldPointToScreen */
#include "sf3/recovered.h"

/* EGSDisplayTransformWorldPointToScreen: SYPHON.MAP name. Transforms a world point into the camera's (+0 frame) view
 * space and projects it: x' = (x/z) * focal, y' = ((y/z) * 4h / 3w) * focal (focal: camera +4, 12-bit fixed point).
 * Returns 7 when the resolution is unknown or the point is at depth 0, else 1. */
int32_t EGSDisplayTransformWorldPointToScreen(int32_t *world, void *camera_, int32_t *out)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfMat;
    typedef struct { void *frame; uint16_t focal; } SfProjCam;
    extern uint32_t GetResolution_l(int16_t *w, int16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
    extern int32_t GetMatrix_l(void *frame, void *relative, SfMat *m) __asm__("EGSFrameGetMatrix");
    extern int ReverseTransform_l(int32_t *point, SfMat *m, int32_t *out) __asm__("EGSGeometry_ReverseTransformPoint");
#define camera ((SfProjCam *)camera_)
    SfMat m;
    int16_t w;
    int16_t h;
    int32_t v;

    GetResolution_l(&w, &h);
    GetMatrix_l(camera->frame, 0, &m);
    ReverseTransform_l(world, &m, out);
    if (w == 0 || out[2] == 0)
        return 7;
    out[0] = EGSMathFIXMul(*&v = EGSMathFIXDiv(out[0], out[2]), camera->focal);
    v = EGSMathFIXDiv(out[1], out[2]);
    v = v * (h << 2) / (w * 3);
    out[1] = EGSMathFIXMul(v, camera->focal);
    return 1;
#undef camera
}
/* SF3 unit: camera_reference | EGSCameraSetReferenceAnim */
#include "sf3/recovered.h"

void EGSCameraSetReferenceAnim(uint8_t *camera, uint8_t *animation)
{
    uint32_t frame;
    *(uint32_t *)(camera + 0x134) = 1;
    *(SfAddress *)(camera + 0x9c) = (SfAddress)(uintptr_t)animation;
    *(SfAddress *)(camera + 0x138) = (SfAddress)(uintptr_t)(camera + 0xf8);
    *(uint32_t *)(camera + 0x104) = 0;
    frame = *(uint32_t *)(animation + 0x18);
    *(SfAddress *)(camera + 0xf8) = (SfAddress)(uintptr_t)animation;
    *(uint32_t *)(camera + 0xfc) = frame;
}

/* SF3 unit: fog_on | EGSDisplayFogOn */
#include "sf3/recovered.h"

int32_t EGSDisplayFogOn(uint8_t *display)
{
    display[0xf0] = 1;
    return 0;
}

/* SF3 unit: fog_color | EGSDisplaySetFogColor */
#include "sf3/recovered.h"

int32_t EGSDisplaySetFogColor(uint8_t *state, const uint8_t *color)
{
    uint8_t value;
    value = color[0];
    state[16] = value;
    state[236] = value;
    value = color[1];
    state[17] = value;
    state[237] = value;
    value = color[2];
    state[18] = value;
    state[238] = value;
    return 0;
}

/* SF3 unit: display_terrain_fog | EGSDisplaySetTerrainFog */
#include "sf3/recovered.h"

extern uint32_t sf3_terrain_fog_word;

void EGSDisplaySetTerrainFog(uint32_t first, uint32_t second)
{
    sf3_terrain_fog_word = (second << 16) + (uint32_t)(int32_t)(int16_t)first;
}


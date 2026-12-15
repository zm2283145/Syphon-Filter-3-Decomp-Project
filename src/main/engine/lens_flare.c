/* SF3 unit: lens_flare_add_light_source | EGSLensFlareAddLightSourceToCamera */
#include "sf3/recovered.h"

/* EGSLensFlareAddLightSourceToCamera: SYPHON.MAP name (ported from SF2). */

/* EGSLensFlareAddLightSourceToCamera: SYPHON.MAP name; stores the light in the first free slot of the camera flare list (unless already present), sizes it from the square root of its distance (at least 1920) and links it. gcc-2.7.2-psx. */
void EGSLensFlareAddLightSourceToCamera(uint8_t *camera, uint8_t *light_)
{
    typedef struct SfFlareLight {
        int32_t id_00;
        uint16_t distance_04;
        uint16_t pad_06;
        int16_t size_08;
        uint16_t flags_0a;
    } SfFlareLight;
    extern int32_t SquareRoot0(int32_t value);
    SfFlareLight *light = (SfFlareLight *)light_;
    SfFlareLight *found;
    SfFlareLight *p;
    int32_t i;
    int32_t id;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    id = light->id_00;
    if (camera) {
        found = 0;
        if (id) {
            list = (SfAddress *)camera;
            for (i = 0, p = (SfFlareLight *)((uint8_t *)list + 0x934); i < 30; i++, p++) {
                if (p->id_00 == 0) {
                    if (!found)
                        found = p;
                } else if (p->id_00 == id)
                    return;
            }
            if (found) {
                *found = *light;
                if (found->size_08 < 0 || !(*(uint32_t *)&found->size_08 & 0x40000)) {
                    found->size_08 = SquareRoot0((uint16_t)(found->distance_04 / 20)) << 8;
                    {
                        int32_t s = 1920;
                        if (s < found->size_08)
                            s = found->size_08;
                        found->size_08 = s;
                    }
                }
                EGSListAdd(list, (uint32_t)found);
            }
        }
    }
}

/* SF3 unit: lens_flare_remove_light_source | EGSLensFlareRemoveLightSourceFromCamera */
#include "sf3/recovered.h"

/* EGSLensFlareRemoveLightSourceFromCamera: name from the SF2 SYPHON.MAP counterpart (same size 152, same position before iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses). Keys: the camera parameter is reused for the flare list, found = 0 before the light test, and a separate list variable assigned inside. Compiled with gcc-2.7.2-psx. */

void EGSLensFlareRemoveLightSourceFromCamera(uint8_t *camera, int32_t light)
{
    int32_t *found;
    int32_t *p;
    int32_t i;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    if (camera) {
        found = 0;
        if (light) {
            list = (SfAddress *)camera;
            for (i = 0, p = (int32_t *)((uint8_t *)list + 0x934); i < 30; i++, p += 3) {
                if (*p == light) {
                    found = p;
                    break;
                }
            }
            if (found) {
                SfAddress node = EGSListFind(list, 0, (uint32_t)found);
                *found = 0;
                EGSListRemove(list, (SfListNode *)node);
            }
        }
    }
}
/* SF3 unit: lens_flare_get_candidates | iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800C14BC (1436 bytes). iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses:
 * SF3 linker symbol of EGSLensFlareUpdateCamera (SF2 counterpart 0x800BE58C is unmatched; no SF1/SF2 source).
 * Walks the display's lens-flare light list, culls each light by range and view cone, computes its
 * brightness, adds visible lights to a list and sets the screen wash-out. Fresh C from the SF3
 * disassembly; the nested Dot12 helper reproduces retail's inlined, stack-resident dot products.
 * Whole function rebuilds byte-exact against SF3 retail; copilot sweep round 17. */

SfAddress iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(uint8_t *camera)
{
    typedef struct { int32_t vx, vy, vz, pad; } Vec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    typedef struct { Mat *obj; uint16_t intensity; int16_t size; int16_t range; uint16_t flags; } Flare;
    typedef struct Node { Flare *data; struct Node *prev; struct Node *next; } Node;
    extern int EGSMath_VectorFuzzyModulus(Vec *v, int32_t *out);
    extern int32_t ModNorm(Vec *v, Vec *n) __asm__("EGSMath_VectorGetModulusAndNormalize");
    extern int32_t SquareRoot12(int32_t value);
    Mat *view;
    uint8_t *disp;
    Vec cp, cd, pos, d, n;
    int32_t dist, dot;
    SfAddress list;
    Node *node;
    Flare *fl;
    Mat *obj;
    auto inline void Dot12(Vec *x, Vec *y, int32_t *r)
    {
        *r = EGSMathFIXMul(x->vx, y->vx) + EGSMathFIXMul(x->vy, y->vy) + EGSMathFIXMul(x->vz, y->vz);
    }
    int32_t range, thresh, s, k, max, t, diff;

    view = *(Mat **)camera;
    disp = *(uint8_t **)(camera + 0x1D4);
    cp.vx = view->t[0];
    cp.vy = view->t[1];
    cp.vz = view->t[2];
    cp.vy = -cp.vy;
    cd.vx = view->m[0][2];
    cd.vy = view->m[1][2];
    cd.vz = view->m[2][2];
    cd.vy = -cd.vy;
    max = 0;
    node = *(Node **)disp;
    list = 0;
    for (; node; node = node->next) {
        fl = node->data;
        range = fl->range;
        obj = fl->obj;
        thresh = range * 6 / 5;
        pos.vx = obj->t[0];
        pos.vy = obj->t[1];
        pos.vz = obj->t[2];
        pos.vy = -pos.vy;
        d.vx = pos.vx - cp.vx;
        d.vy = pos.vy - cp.vy;
        d.vz = pos.vz - cp.vz;
        EGSMath_VectorFuzzyModulus(&d, &dist);
        if (dist >= thresh)
            continue;
        dot = d.vx * cd.vx + d.vy * cd.vy + d.vz * cd.vz;
        if (dot <= 0)
            continue;
        dist = ModNorm(&d, &n);
        if (range < dist)
            continue;
        Dot12(&n, &cd, &dot);
        if (dot < 0x800)
            continue;
        s = 0x1000;
        if (dot < 0x1000)
            s = ((dot - 0x800) << 13) / 4096;
        if (*(uint32_t *)&fl->range & 0x10000) {
            Vec v;
            int32_t a;
            v.vx = obj->m[0][2];
            v.vy = obj->m[1][2];
            v.vz = obj->m[2][2];
            v.vy = -v.vy;
            Dot12(&n, &v, &a);
            if (!(*(uint32_t *)&fl->range & 0x80000))
                a = -a;
            if (a > 0xFC2)
                k = 0x1000;
            else if (a > 0x800)
                k = ((a - 0x800) << 12) / 1986;
            else
                k = 0;
            if (!(*(uint32_t *)&fl->range & 0x20000)) {
                k = k * k / 4096;
                k = k * k / 4096;
                k = k * k / 4096;
                k = k * k / 4096;
            }
            s = s * k / 4096;
        }
        if (dist > 0x100) {
            int32_t m = 0x100;
            if (m < dist)
                m = dist;
            k = 0x100000 / m;
            if (!(*(uint32_t *)&fl->range & 0x20000)) {
                if (!(*(uint32_t *)&fl->range & 0x40000))
                    k = k * k / 4096;
                else
                    k = k * (range - dist) / (range - 0x100);
            } else {
                int32_t lim = range - 0x100;
                if (lim < dist)
                    k = k * (range - dist) / (range - lim);
            }
            s = s * k / 4096;
        }
        s = EGSMathFIXMul(s, fl->intensity);
        if (s == 0)
            continue;
        {
            int32_t m = 0x1000;
            if (s < m)
                m = s;
            s = m;
        }
        fl->size = SquareRoot12(s);
        {
            int32_t m = s;
            if (m < max)
                m = max;
            max = m;
        }
        if (!(*(uint32_t *)&fl->range & 0x20000))
            EGSListAdd(&list, (uint32_t)fl);
    }
    max = max * 255 / 4096;
    diff = max - disp[0xA9C];
    t = diff * 3 / 4;
    if (t == 0) {
        int32_t sg = diff > 0 ? 1 : diff >> 31;
        t = sg;
    }
    max = disp[0xA9C] + t;
    EGSDisplaySetScreenWashOutBrightness(camera, max);
    disp[0xA9C] = max;
    return list;
}

/* SF3 unit: lens_flare_calculate_positions | iEGSLensFlareCalculatePositionsAndRegisterInDisplay */
#include <stdint.h>

/* SF3 MAIN 0x800C1A58 (1020 bytes). iEGSLensFlareCalculatePositionsAndRegisterInDisplay: SF3 linker
 * symbol of EGSLensFlareUpdateCamera. For each of the four flare rings, positions every lens-flare quad
 * of the three display sets from the screen projection of its candidate light, colours it by the light's
 * power, and adds or removes the quad from the display. Fresh C from the SF3 disassembly; no SF1/SF2 source.
 * The quad slot is addressed as a byte offset (set + (i << 2)): retail adds the shifted ring index after
 * the set pointer, which an i * 4 / prim[i] index does not reproduce.
 * Whole function rebuilds byte-exact against SF3 retail; copilot sweep round 17. */

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;

typedef struct {
    int32_t used;
    int32_t w4;
    int32_t w8;
    int32_t rgbc;
    int32_t xy0;
    int32_t uv0;
    int32_t xy1;
    int32_t uv1;
    int32_t xy2;
    int32_t uv2;
    int32_t xy3;
    int32_t uv3;
} FlarePrim;

typedef struct {
    FlarePrim *prim[4];
    uint8_t pad[0x310 - 0x10];
} FlareSet;

typedef struct {
    int32_t hdr;
    FlareSet set[3];
} FlareSets;

typedef struct {
    int32_t n;
    SVECTOR q[4][4];
} FlareRing;

typedef struct {
    uint8_t pad0[0x14];
    int32_t x, y, z;
} FlareModel;

typedef struct {
    FlareModel *model;
    uint16_t pad4;
    uint16_t power;
} FlareSrc;

typedef struct FlareNode {
    FlareSrc *src;
    int32_t w4;
    struct FlareNode *next;
} FlareNode;

typedef struct {
    int32_t w0;
    uint16_t len;
    uint8_t pad6[0x1D4 - 6];
    FlareSets *sets;
} FlareObj;

extern int32_t D_80119884[4];
extern int32_t D_801198B4[4];
extern FlareRing D_801198C4[4];
extern int32_t D_801411C0[4];
extern int32_t D_801411D0[4];

void func_800F3B10();
void EGSDisplaySetupTransformWorldToScreen(FlareObj *);
void func_80102FD4(int32_t);
void EGSDisplayTransformWorldToScreen(VECTOR *, VECTOR *);
void EGSDisplayAddPoly(FlareObj *, FlarePrim *);
void EGSDisplayDeletePoly(FlareObj *, FlarePrim *);
void func_800F3BB4(void);
int abs(int);

void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(FlareObj *obj, FlareNode *list)
{
    FlareSet *sets;
    int32_t len;
    int32_t i;
    int32_t d;
    int32_t cnt;
    SVECTOR *q;
    int32_t color;
    VECTOR in;
    VECTOR out;
    int32_t j, k;
    FlareNode *node;
    FlarePrim *first;
    FlarePrim *prim;
    SVECTOR *v;
    FlareModel *m;
    FlareSrc *s;
    int32_t a;
    uint8_t vis;
    int32_t t;

    sets = obj->sets->set;
    len = obj->len;
    func_800F3B10();
    EGSDisplaySetupTransformWorldToScreen(obj);
    for (i = 0; i < 4; i++) {
        t = D_80119884[i] * len / 4096;
        cnt = D_801198C4[i].n;
        q = D_801198C4[i].q[0];
        d = len + t;
        if (list != 0)
            func_80102FD4(abs(d));
        node = list;
        for (j = 0; j < 3; j++) {
            first = *(FlarePrim **)((uint8_t *)(sets + j) + (i << 2));
            if (node != 0) {
                s = node->src;
                m = s->model;
                in.vx = m->x;
                in.vy = m->y;
                in.vz = m->z;
                in.vy = -in.vy;
                EGSDisplayTransformWorldToScreen(&in, &out);
                if (d < 0) {
                    out.vx = -out.vx;
                    out.vy = -out.vy;
                    out.vz = -out.vz;
                }
                a = s->power * D_801198B4[i] / 4096;
                a = a * 255 / 4096;
                color = (a << 16) + (a << 8) + a;
                vis = 0;
                if ((out.vx < 0 ? -out.vx : out.vx) < D_801411C0[i] &&
                    (out.vy < 0 ? -out.vy : out.vy) < D_801411D0[i])
                    vis = a != 0;
                v = q;
                for (k = 0; k < cnt; k++) {
                    if (vis) {
                        first[k].xy0 = ((-out.vy + q[k * 4 + 0].vy) << 16) + (out.vx + q[k * 4 + 0].vx);
                        first[k].xy1 = ((-out.vy + q[k * 4 + 1].vy) << 16) + (out.vx + q[k * 4 + 1].vx);
                        first[k].xy2 = ((-out.vy + q[k * 4 + 2].vy) << 16) + (out.vx + q[k * 4 + 2].vx);
                        first[k].xy3 = ((-out.vy + q[k * 4 + 3].vy) << 16) + (out.vx + q[k * 4 + 3].vx);
                        first[k].rgbc = (first[k].rgbc & 0xFF000000) | color;
                        if (first[k].used == 0)
                            EGSDisplayAddPoly(obj, &first[k]);
                    } else if (first[k].used != 0) {
                        EGSDisplayDeletePoly(obj, &first[k]);
                    }
                }
                node = node->next;
            } else {
                for (k = 0; k < 4; k++) {
                    if (first[k].used != 0)
                        EGSDisplayDeletePoly(obj, &first[k]);
                }
            }
        }
    }
    func_800F3BB4();
}

/* SF3 unit: lens_flare_update_camera | EGSLensFlareUpdateCamera */
#include "sf3/recovered.h"

SfAddress iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(SfAddress camera);
void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(SfAddress camera, SfAddress list);

void EGSLensFlareUpdateCamera(SfAddress camera)
{
    SfAddress list;

    if (*(SfAddress *)(uintptr_t)(camera + 0x1d4u) != 0) {
        list = 0;
        list = iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(camera);
        iEGSLensFlareCalculatePositionsAndRegisterInDisplay(camera, list);
        EGSListFlush(&list);
    }
}


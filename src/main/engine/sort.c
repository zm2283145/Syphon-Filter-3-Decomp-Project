/* SF3 unit: sort_hmds | SortHMDs */
#include "sf3/main_names.h"
#include <stdint.h>
#include "sf3/gte.h"

typedef struct SfHmdPos {
    uint8_t pad0[4];
    int16_t r, g, b;
    int16_t level;
    uint8_t pad12[6];
    int16_t fade;
} SfHmdPos;

typedef struct SfHmdInfo {
    uint8_t pad0[32];
    void *hmd;
    void *hmdNear;
    uint32_t flags;
} SfHmdInfo;

typedef struct SfHmdObj {
    uint8_t pad0[8];
    uint8_t flags8, flags9, flags10, flags11;
    void *matrix;
    SfHmdInfo *info;
    uint16_t id;
    uint8_t pad22[2];
    void *p24;
    SfHmdPos *pos;
    uint8_t pad32[4];
    void *p36;
} SfHmdObj;

typedef struct SfHmdList {
    SfHmdObj *obj;
    uint8_t pad4[4];
    struct SfHmdList *next;
} SfHmdList;

typedef struct SfHmdCamera {
    uint8_t pad0[6];
    uint16_t flags;
    uint8_t pad8;
    uint8_t sniper;
    uint8_t pad10[146];
    SfHmdObj *self;
} SfHmdCamera;

typedef struct SfHmdOT {
    uint32_t length;
    uint32_t *org;
    uint32_t offset;
    uint32_t point;
    uint32_t *tag;
} SfHmdOT;

typedef struct SfHmdImage {
    uint8_t pad0[4];
    uint32_t start;
    uint32_t cur;
    uint32_t base;
    uint32_t packets[6];
    int32_t depth[6];
    int32_t count;
} SfHmdImage;

typedef struct SfHmdRect {
    int16_t x, y, w, h;
} SfHmdRect;

typedef struct SfHmdMove {
    uint32_t w[6];
} SfHmdMove;

typedef struct SfHmdPointSource {
    uint32_t active;
    uint8_t pad4[28];
    SfHmdObj *obj;
    uint8_t pad36[8];
} SfHmdPointSource;

typedef struct SfHmdText {
    char c[7];
} SfHmdText;

typedef struct SfHmdOwner {
    uint8_t pad0[32];
    uint8_t *info;
} SfHmdOwner;

extern uint32_t gTerrainFog;
extern int32_t gTerrainFogEnable;
extern SfHmdOwner **gGobjArray;
extern SfHmdList *contactList;
extern int16_t bufferIndex;
extern uint32_t GsOUT_PACKET_P;
extern int32_t gPointSourceCount;
extern SfHmdText lastMessage;
extern int16_t D_80121A8C;
extern void *gHMDDLA;
extern int32_t D_80121A84;
extern uint8_t D_80121A8E;
extern int32_t gImagePtr;
extern int32_t gInfraredMode;
extern void (*mEGSHMDAnimationFinishedCallback)(void);
extern int32_t D_80121A6C;
extern int32_t D_80121A74;
extern uint32_t gImageSize;
extern uint32_t D_80121A70;
extern void *sf3_infrared_model;
extern SfHmdText D_80121A90;
extern uint8_t gDLA_none[];
extern uint8_t gNPCGouraudLight[];
extern uint8_t lightVector[];
extern SfHmdImage gImages[];
extern SfHmdOT hmdOtbl[];
extern SfHmdOT gOtbl[];
extern SfHmdObj *D_801259C0[];
extern int16_t D_801259D8[];
extern SfHmdObj *D_801259E4[];
extern uint32_t *D_80125E20[];
extern SfHmdMove D_80125A00[];
extern SfHmdRect D_80125F8C[];
extern SfHmdPointSource D_80123340[];

extern uint8_t SniperModeHasScope(SfHmdOwner *owner);
extern void InitImages(void);
extern void EGSDisplaySetupGTE(void *matrix);
extern int EGSDisplayOnScreen(int range, int limit);
extern void InitPointSources(SfHmdCamera *camera);
extern int EGSDisplayHMDSortOffset(SfHmdCamera *camera, SfHmdObj *obj);
extern void GsClearOt(int offset, int point, SfHmdOT *ot);
extern void GsSetFlatLight(int id, void *light);
extern void SetDrawMove(SfHmdMove *p, SfHmdRect *rect, int x, int y);
extern void AddPrim(void *ot, void *p);
extern void DoSortHMD(void *hmd, int key, uint32_t *ot, SfHmdObj *obj);
extern int CollisionGobjLimitSortZByFaceBelow(SfHmdOwner *gobj, int value, int offset);
extern void GsSortOt(SfHmdOT *src, SfHmdOT *dst);
extern void FinalizePointSources(SfHmdCamera *camera);
static inline int SfMin(int a, int b)
{
    if (a > b)
        a = b;
    return a;
}

static inline int SfClamp(int v, int lo, int hi)
{
    if (v < lo)
        v = lo;
    return SfMin(v, hi);
}

/* FORCED: a second min helper shape (if/return) for the fog brightening adds; SfMin there: 490 words differ */
static inline int SfMinI(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

/* SortHMDs (SF3 US 0x80019C10, 3724 bytes; SF2 SortHMDs 0x8001984C, SF1 0x800D0058): sort the frame's HMD models -
 * collect the visible ones (up to six) from the list, then fog/light each one, build its draw-move texture prim and
 * DoSortHMD it into its own ordering table (infrared view: into a per-frame packet image), then hand the non-self
 * models to the point-source lighting. Struct and field names are local guesses. */
void SortHMDs(SfHmdCamera *camera, SfHmdList *list, int otIndex)
{
    SfHmdObj *objs[6];
    int16_t depths[6];
    SfHmdObj *self;
    int n;
    int sniper;
    int fogStart;
    int start;
    int far;
    int range;
    int fogOn;
    uint32_t scrim;
    uint8_t infrared;
    SfHmdOwner *owner;
    uint8_t noScope;
    uint8_t pointSources;
    void *hmd;
    int16_t sortOffset;
    uint8_t isSelf;
    int tex;
    uint32_t fog;
    int k;
    SfHmdImage *image;
    int index;
    int falloff;

    fog = gTerrainFog;
    fogStart = fog & 0xFFFF;
    n = 0;
    start = fogStart;
    sniper = camera->sniper;
    self = camera->self;
    k = 0;
    if (sniper)
        start = fogStart + (fogStart >> 3);
    /* FORCED: single-use falloff temporary - expands the shift count before the 4096 constant (inline: 3728 B) */
    falloff = ((int)fog >> 16) - 1;
    fogOn = gTerrainFogEnable;
    scrim = 0;
    infrared = 0;
    pointSources = 0;
    far = start + ((4096 - start) >> falloff);
    range = far - start;
    owner = gGobjArray[self->id & 0x3FF];
    image = 0;
    /* FORCED: dead init of the function-scope index - its first set before cse's block start makes cse keep 'index = gImagePtr' as a copy (retail 'move a0,v0'); block-local index: no copy, 3716 B */
    index = 0;
    if (!sniper || (camera->flags & 0x200))
        pointSources = 1;
    D_80121A8C = 0;
    if (fogOn && range <= 0)
        fogOn = 0;
    noScope = !SniperModeHasScope(owner);
    gHMDDLA = gDLA_none;
    D_80121A84 = 0;
    if (camera->flags & 0x10)
        infrared = 1;
    if (list && camera->sniper)
        list = contactList;
    if (D_80121A8E) {
        D_80121A8E = 0;
        InitImages();
    }
    if (camera->flags & 0x10) {
        index = gImagePtr++;
        if (gImagePtr == 5)
            gImagePtr = 0;
        image = &gImages[index];
        image->count = 0;
    }
    for (; list; list = list->next) {
        SfHmdObj *obj = list->obj;
        uint32_t flags = obj->info->flags;
        if ((flags & 0x400000) && obj->p24 && obj->p36 && !(obj->flags8 & 8) && !(flags & 0x2000000)) {
            int16_t d;
            EGSDisplaySetupGTE(obj->matrix);
            d = EGSDisplayOnScreen(8000, 240);
            if (d >= 1001 && !sniper)
                d = EGSDisplayOnScreen(8000, 205);
            if (obj == self && (!owner->info[944] || ((camera->flags & 0x10) && gInfraredMode != 3)))
                d = 0;
            else if (d) {
                if (n >= 6)
                    n = 5;
                objs[n++] = obj;
                depths[k++] = d;
            } else
                obj->pos->fade = 100;
            if (obj == self)
                D_80121A6C = d;
        }
        obj->flags8 &= 0xBF;
        obj->flags9 &= 0xDF;
    }
    if (!sniper && mEGSHMDAnimationFinishedCallback)
        mEGSHMDAnimationFinishedCallback();
    if (pointSources)
        InitPointSources(camera);
    /* FORCED: fogStart reused as the index of both later loops (own index variables: 3716 B) */
    for (fogStart = 0; fogStart < n; fogStart++) {
        SfHmdObj *obj = objs[fogStart];
        SfHmdInfo *info = obj->info;
        SfHmdPos *pos = obj->pos;
        int ot;
        int16_t d;
        uint16_t flags;
        int16_t r, g, b;
        int16_t level;
        ot = fogStart * 4 + (sniper ? 2 : 0) + bufferIndex;
        hmd = info->hmd;
        d = depths[fogStart];
        flags = camera->flags;
        isSelf = obj == self;
        tex = obj->flags9 & 0xF;
        if (obj == camera->self) /* FORCED: re-read of camera->self right after isSelf (no call between; isSelf / self: not exact) */
            flags &= 0xFFDF;
        if (obj->flags10 & 1)
            pos->level = SfMin(pos->level + 1, 255);
        level = pos->level << 4;
        r = SfClamp(pos->r - level, 0, 2400);
        g = SfClamp(pos->g - level, 0, 2400);
        b = SfClamp(pos->b - level, 0, 2400);
        sortOffset = EGSDisplayHMDSortOffset(camera, obj);
        pos->fade = 0;
        D_80121A74 = 500;
        if (infrared)
            gte_ldbkdir(0, 3000, 0);
        else {
            if (fogOn && far < d && !sniper && !(obj->flags10 & 0x10)) {
                pos->fade = 100;
                continue;
            }
            if (fogOn && start < d) {
                int t = far - d;
                pos->fade = 100 - t * 100 / range;
                if (d >= 512 && info->hmdNear) {
                    int add;
                    /* FORCED: max(1024 - d, 0) spelled with a t0 temporary (SfPos: 21 words; if (d < 1024): 22) */
                    int x = 0;
                    int t0 = 1024 - d;
                    if (t0 > 0)
                        x = t0;
                    D_80121A74 = (x * 125 >> 7) * t / range;
                    add = 500 - D_80121A74;
                    if (add > 0) {
                        r = SfMinI(r + add, 4095);
                        g = SfMinI(g + add, 4095);
                        b = SfMinI(b + add, 4095);
                    }
                } else {
                    /* FORCED: max(1024 - d, 0) spelled with a t0 temporary (SfPos: 21 words; if (d < 1024): 22) */
                    int x = 0;
                    int t0 = 1024 - d;
                    if (t0 > 0)
                        x = t0;
                    D_80121A74 = x * 125 >> 7;
                }
                gte_ldbkdir(r * t / range, g * t / range, b * t / range);
            } else if (d >= 512 && info->hmdNear) {
                int add;
                /* FORCED: max(1024 - d, 0) spelled with a t0 temporary (SfPos: 21 words; if (d < 1024): 22) */
                int x = 0;
                int t0 = 1024 - d;
                if (t0 > 0)
                    x = t0;
                D_80121A74 = x * 125 >> 7;
                add = 500 - D_80121A74;
                if (add > 0) {
                    r = SfMinI(r + add, 4095);
                    g = SfMinI(g + add, 4095);
                    b = SfMinI(b + add, 4095);
                }
                gte_ldbkdir(r, g, b);
            } else
                gte_ldbkdir(r, g, b);
        }
        GsClearOt(0, 0, &hmdOtbl[ot]);
        if (info->hmdNear && d >= 1024 && noScope)
            hmd = info->hmdNear;
        if (flags & 0x10) {
            if (infrared) {
                scrim = GsOUT_PACKET_P;
                D_80121A70 = image->base + gImageSize;
                if (image->count == 0) {
                    image->start = image->base;
                    GsOUT_PACKET_P = image->base;
                } else
                    GsOUT_PACKET_P = image->cur;
                image->packets[image->count] = GsOUT_PACKET_P;
                image->depth[image->count++] = d >> 2;
                if (obj == camera->self)
                    hmd = info->hmd;
                else
                    hmd = sf3_infrared_model;
            } else
                flags = (flags & 0xFFEF) | 0x8000;
        }
        if (d < 70) {
            if (isSelf && !(obj->flags11 & 0x20)) {
                if (d < 37) {
                    if (infrared) {
                        GsOUT_PACKET_P = scrim;
                        if (--image->count == 0)
                            image->start = 0;
                    }
                    continue;
                }
                obj->flags9 |= 0x20;
                flags |= 0x8000;
            }
        }
        GsSetFlatLight(1, isSelf ? lightVector : gNPCGouraudLight);
        {
            uint32_t *otp = hmdOtbl[ot].org + 128;
            D_801259C0[D_80121A8C] = obj;
            D_80125E20[D_80121A8C] = otp;
            D_801259D8[D_80121A8C++] = d;
            if (tex != 15) {
                SfHmdMove *move = &D_80125A00[ot];
                SfHmdRect *rect = &D_80125F8C[ot];
                rect->x = (tex & 3) * 16 + 832;
                rect->y = (tex >> 2) * 64 + 256;
                rect->w = 16;
                rect->h = 64;
                SetDrawMove(move, rect, 896, 0);
                AddPrim(hmdOtbl[ot].org + 255, move);
            }
            /* FORCED: identical-arm if (SF1 has distinct arms) - the extra call/test at loop time keeps the infrared test unhoisted (one call: slots and the dead reload differ) */
            if (*(uint32_t *)hmd & 1)
                DoSortHMD(hmd, (flags << 16) + d, otp, obj);
            else
                DoSortHMD(hmd, (flags << 16) + d, otp, obj);
        }
        if (infrared) {
            image->cur = GsOUT_PACKET_P;
            if (image->cur - image->start > gImageSize)
                lastMessage = D_80121A90;
            GsOUT_PACKET_P = scrim;
        }
        if (!sniper && !isSelf)
            D_801259E4[D_80121A84++] = obj;
        {
            int z = (d >> 2) + sortOffset;
            if (z <= 0)
                z = 1;
            if (isSelf)
                z = CollisionGobjLimitSortZByFaceBelow(owner, z, -1);
            hmdOtbl[ot].point = z;
        }
        GsSortOt(&hmdOtbl[ot], &gOtbl[otIndex]);
    }
    if (pointSources) {
        for (fogStart = 0; fogStart < D_80121A84; fogStart++) {
            int c = gPointSourceCount;
            if (c >= 10)
                break;
            D_80123340[c].active = 0;
            gPointSourceCount = c + 1;
            D_80123340[c].obj = D_801259E4[fogStart];
        }
        FinalizePointSources(camera);
    }
}
/* SF3 unit: display_register_infrared_model | EGSDisplayRegisterInfraredModel */
#include "sf3/recovered.h"

void EGSDisplayRegisterInfraredModel(uint32_t model)
{
    sf3_infrared_model = model;
}

/* SF3 unit: display_request_animate_hmd | EGSDisplayRequestAnimateHMD */
#include "sf3/recovered.h"

void EGSDisplayRequestAnimateHMD(SfHmdRequestView *display)
{
    const SfHmdRequestStateView *state =
        (const SfHmdRequestStateView *)(uintptr_t)display->state_10;
    uint32_t flags = state->flags_28;

    if ((flags & 0x00400000u) && display->pointer_18 && display->pointer_24 &&
        !(display->flags_08 & 8u) && !(flags & 0x02000000u)) {
        EGSDisplayAnimateHMD(display);
    }
}

/* SF3 unit: egs_display_animate_hmd | EGSDisplayAnimateHMD */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_animate_hmd.c; names from the SF2 SYPHON.MAP. */

void EGSDisplayAnimateHMD(SfDisplayHmdRequestView *view)
{
    uint8_t *display = (uint8_t *)view;
    extern void EGSDisplayHAnimate(uint8_t *, uint8_t *, int);
    extern SfAddress gHADoneCallback;
    uint8_t *node = *(uint8_t **)(display + 32);
    uint8_t *obj;
    if (*(int *)(display + 24) && *(int *)(display + 36)) {
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int *)(obj + 40) == 0 || *(int *)(obj + 40) == 0x4000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        node = *(uint8_t **)((uint8_t *)view + 32);
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int *)(obj + 40) == 0x8000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        if (gHADoneCallback)
            ((void (*)(uint8_t *))gHADoneCallback)(display);
    }
}

/* SF3 unit: egs_display_h_animate | EGSDisplayHAnimate */
/* SF3 MAIN 0x8001AC10: ported from SF2 src/recovered/sf2_sweep_round13.c (EGSDisplayHAnimate) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* EGSDisplayHAnimate: Advances a hierarchical animation stream: handles loop and end markers, fires the sequence callback, decodes the next frame and stops the animation when it ends. */
void EGSDisplayHAnimate(uint8_t *display, uint8_t *sq) {
    uint8_t *cur;
    uint8_t *def;
    uint8_t *base;
    int32_t tag;
    int32_t flags;
    int32_t (*cb)(uint8_t *, int32_t, int32_t);
    uint8_t *owner;
    /* Register hint: retail keeps the sequence pointer in s2 and the cursor in s1. */
    register uint8_t *seq __asm__("$18") = sq;

    owner = display;
    cur = *(uint8_t **)(seq + 0x10);
    def = *(uint8_t **)(*(uint8_t **)(display + 0x10) + 0x20);
    if ((cur[0] & 0xF0) != 0xF0) {
        return;
    }
    tag = cur[1];
    *(int32_t *)(seq + 0x14) = tag;
    if (tag == 0xFC && (*(int32_t *)(seq + 8) & 0x10000000)) {
        *(uint8_t **)(seq + 0x10) = *(uint8_t **)(seq + 0xC);
        cur = *(uint8_t **)(seq + 0x10);
        tag = cur[1];
        *(int32_t *)(seq + 0x14) = tag;
    }
    flags = *(int32_t *)(seq + 0x20);
    if ((flags & 0x04000000) && (flags & 0xFF) == tag) {
        cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
        if (cb != 0) {
            base = *(uint8_t **)(seq + 0xC);
            cb(display, tag | 0x04000000, *(int32_t *)(seq + 0x24));
            if (*(uint8_t **)(seq + 0xC) != base) {
                return;
            }
        }
    }
    cur += 2;
    cur = (uint8_t *)iEGSDisplayAnimateFromStream(cur + 2, (tag << 16) | *(int32_t *)(def + 4), owner, cur[1] | (cur[0] << 8));
    *(uint8_t **)(seq + 0x10) = cur;
    if (cur[1] != 0xFC) {
        return;
    }
    if ((*(int32_t *)(seq + 8) & 0x10000000) && --*(int32_t *)(seq + 0x2C) != 0) {
        if (*(int32_t *)(seq + 0x20) & 0x10000000) {
            cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
            if (cb != 0) {
                cb(display, 0x10000000, *(int32_t *)(seq + 0x24));
            }
        }
    } else {
        EGSDisplayHAStop(display, *(int16_t *)(seq + 4));
    }
}

/* SF3 unit: display_set_gte_ambient | EGSDisplaySetGTEAmbient */
#include "sf3/recovered.h"
#include "sf3/gte.h"

/* Loads the GTE background (ambient) colour registers RBK/GBK/BBK. */
void EGSDisplaySetGTEAmbient(int32_t red, int32_t green, int32_t blue)
{
    gte_ldbkdir(red, green, blue);
}
/* SF3 unit: sort_damage | SortDamage */
/* SortDamage: name by position from the SF2 prototype SYPHON.MAP (follows gSortInfo). Sorts every active damage decal
 * of gDamagePolys (60 records of 56 bytes: four SVECTOR corners, active word at +32, four uv words at +40) into the
 * ordering table of display buffer 'buffer', using the current camera's 0x10 flag to pick the decal colour. */
#include <stdint.h>
typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
typedef struct { int16_t v[4][4]; int32_t active; int32_t pad; uint32_t uv[4]; } DamagePoly; /* 56 bytes */
typedef struct { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[472]; } EGSCamera; /* 480 bytes */
extern DamagePoly gDamagePolys[60];
extern GsOT gOtbl[];
extern EGSCamera gCameraArray[];
extern uint16_t gCurrentCamera;
extern void EGSDisplaySortDamage(void *poly, int flag, uint32_t *ot, uint32_t *uv);

void SortDamage(int buffer)
{
    DamagePoly *d;
    int i;

    for (i = 0; i < 60; i++) {
        d = &gDamagePolys[i];
        if (d->active)
            EGSDisplaySortDamage(d, gCameraArray[gCurrentCamera].flags & 0x10, gOtbl[buffer].org, d->uv);
    }
}

/* SF3 unit: i_fog_end | iFogEnd */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_fog_end.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int iFogEnd(int value)
{
    int lo = value & 0xffff;
    int shift = (value >> 16) - 1;
    if (value == 0)
        return 8192;
    return lo + ((4096 - lo) >> shift);
}

/* SF3 unit: sort_emds | SortEMDs */
/* Adapted from the MIT SF2 team source src/recovered/sf2_sort_emds.c at 1a7b9297. */
#include "sf2/recovered.h"
/* SortEMDs: save camera lighting, sort the visible sectors, then restore the
 * point sources. FORCED: local typed aliases and the constraints noted below. */
typedef struct SeMat {
    int16_t m[3][3];
    int16_t pad;
    int32_t t[3];
} SeMat;
typedef struct SeFrame {
    SeMat matrix;
} SeFrame;
typedef struct SeSect {
    int16_t h0;
    int16_t id;
} SeSect;
typedef struct SeModel {
    uint8_t pad00[32];
    SeSect *sect;
    SeSect *sectAlt;
    uint32_t flags;
} SeModel;
typedef struct SeCam SeCam;
typedef struct SeAnim {
    uint8_t pad00[8];
    uint8_t flags8;
    uint8_t pad09;
    uint8_t flags10;
    uint8_t flags11;
    SeFrame *frame;
    SeModel *model;
    uint8_t pad14[4];
    SeCam *camera;
} SeAnim;
typedef struct SeMon {
    int32_t active;
} SeMon;
struct SeCam {
    SeFrame *frame;
    uint16_t projection;
    uint16_t flags;
    uint8_t pad08;
    uint8_t index;
    uint8_t pad0a[146];
    SeMon *monitor;
    uint8_t pada0[157];
    uint8_t visible[103];
    SeAnim *gabe;
};
typedef struct SeNode {
    void *data;
    void *prev;
    struct SeNode *next;
} SeNode;
typedef struct SeFl {
    uint8_t pad00[4];
    uint32_t flags;
    uint8_t pad08[56];
    uint8_t bits[4];
} SeFl;
typedef struct SeOT {
    int32_t length;
    uint32_t *org;
    uint8_t pad08[12];
} SeOT;
typedef struct SeVec {
    int32_t x, y, z, pad;
} SeVec;
typedef struct SeScratch {
    uint8_t pad000[1020];
    int32_t cameraKey;
} SeScratch;
extern SeOT seOtbl[] __asm__("gOtbl");
extern int32_t gObjectFog, gTerrainFog, gFogFlag, D_80121950, gFlashEffect, gPointSourceCount,
    gTerrSectorCount, D_80121AA0;
extern uint8_t *D_80121990;
extern uint8_t gGabeInCamera, D_80121A99;
extern SeNode *gFlashlightList;
extern SeFrame gEGSIdentityMatrix;
extern SeFrame *D_8012333C, *D_80123368;
typedef struct SePos {
    uint16_t x, y, z;
} SePos;
extern SePos D_80123348, D_80123374;
extern int32_t iFogEnd(int32_t fog);
extern SeAnim *seGetPointSector(SeCam *camera, SeVec *point) __asm__("EGSDisplayGetPointSector");
extern void EGSDisplaySetupGTE(SeFrame *frame);
extern void SortDamage(int32_t sortBuffer);
extern void seSetup(SeFrame *frame) __asm__("iegsDisplay_8001D98C");
extern int32_t EGSDisplayOnScreen(int32_t a, int32_t b);
extern void seGetPosition(SeFrame *frame, SeFrame *relative, SeVec *pos) __asm__("EGSFrameGetPosition");
extern uint8_t iegsDisplay_80020F9C(SeModel *model);
extern void seSortSector(SeSect *sect, uint32_t flags, uint32_t *ot,
                         SeAnim *anim) __asm__("EGSDisplaySortSector");
extern void EGSDisplayRunAnimatedLights(uint32_t light);
static inline int32_t SeBitTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    {
        int32_t word = index >> 5;
        uint32_t mask = 1u << (index & 0x1f);
        return bits[word] & mask;
    }
}
void SortEMDs(SeCam *camera, SeNode *anims, int32_t sortBuffer)
{
    extern int32_t D_80121A9C;
    uint32_t lights[31];
    SeVec pt;
    SeVec pos;
    uint8_t first;
    int32_t objFog, objFogEnd, terrFogEnd, nLights;
    uint32_t *org;
    int32_t camSec, gabeSec, lod;
    uint16_t px, py, pz, qx, qy, qz;
    int32_t nSrc, maxDist;
    int32_t proj;
    SeFrame *frame;
    SeAnim *anim;
    SeNode *node;
    SeModel *model;
    SeAnim *sec;
    SeSect *sect;
    int32_t id;
    uint32_t flags;
    int32_t tilt, i;
    uint8_t ident, fogSet, onScreen;

    first = 1;
    objFogEnd = 0;
    nLights = 0;
    objFog = gObjectFog;
    frame = camera->frame;
    org = seOtbl[sortBuffer].org;
    if (camera->gabe)
        gabeSec = camera->gabe->model->flags & 0x20000;
    else
        gabeSec = 0;
    px = D_80123348.x;
    maxDist = 2400;
    /* FORCED: keep the projection load between the distance spill and py. */
    proj = camera->projection;
    __asm__("" : "=r"(proj) : "0"(proj));
    py = D_80123348.y;
    pz = D_80123348.z;
    qx = D_80123374.x;
    qy = D_80123374.y;
    qz = D_80123374.z;
    nSrc = gPointSourceCount;
    if (proj > 42u)
        maxDist = 1600;
    for (tilt = 0; tilt < gTerrSectorCount; tilt++)
        camera->visible[tilt] = 0;
    D_80121990 = camera->visible;
    terrFogEnd = iFogEnd(gTerrainFog);
    terrFogEnd = (terrFogEnd >> 2) + terrFogEnd;
    D_80121950 = terrFogEnd;
    if (objFog)
        objFogEnd = iFogEnd(objFog);
    ((SeScratch *)0x1F800000)->cameraKey =
        (uint32_t)frame->matrix.t[0] + ((uint32_t)frame->matrix.t[2] << 16);
    {
        SeFrame *f = camera->frame;

        pt.x = f->matrix.t[0];
        pt.y = f->matrix.t[1];
        pt.z = f->matrix.t[2];
        pt.y = -pt.y;
    }
    sec = seGetPointSector(camera, &pt);
    if (sec)
        camSec = sec->model->flags & 0x20000;
    else
        camSec = 666;
    if (camera->index || (camera->monitor && !camera->monitor->active) || (camera->flags & 0x10))
        gGabeInCamera = 0;
    else
        gGabeInCamera = 1;
    {
        SeFrame *f = camera->frame;

        pt.x = f->matrix.m[0][2];
        pt.y = f->matrix.m[1][2];
        pt.z = f->matrix.m[2][2];
        pt.y = -pt.y;
    }
    tilt = abs(pt.y);
    if (tilt < 1401) {
        if (tilt < 1101) {
            lod = 384;
            if (tilt <= 900)
                lod = D_80121A9C;
        } else
            lod = 512;
    } else
        lod = 1024;
    if (camera->index == 0) {
        D_80121AA0++;
        if (gFlashEffect > 0)
            gFlashEffect--;
    }
    for (; anims != 0; anims = anims->next) {
        /* FORCED: the duplicate cursor input keeps the list traversal in its retail register. */
        __asm__("" : : "r"(anims), "r"(anims));
        anim = anims->data;
        model = anim->model;
        fogSet = 0;
        if (!(model->flags & 0x1000000) || (anim->flags8 & 8))
            continue;
        flags = lod;
        D_80121A99 = 0;
        ident = anim->frame == &gEGSIdentityMatrix;
        if (!ident || gFlashlightList || first || gFlashEffect > 0) {
            if (first) {
                EGSDisplaySetupGTE(&gEGSIdentityMatrix);
                SortDamage(sortBuffer);
                first = 0;
            }
            seSetup(anim->frame);
            if (gFlashlightList)
                flags |= 0x80000000;
            if (gFlashEffect > 0)
                flags |= 0x40000000;
        }
        if (camera->flags & 0x10)
            flags = 0x200000C8;
        else if (camera->flags & 0x20)
            flags |= 0x4000000;
        if (model->flags & 0x200000) {
            fogSet = 1;
            gFogFlag = 16383;
            D_80121950 = 8192;
        }
        if (!ident) {
            flags = (flags & 0xFFFF0000) | ((flags & 0xFFFF) << 1);
            if (model->flags & 0x40000) {
                seOtbl[sortBuffer].org = org + 64;
                D_80121A99 = 64;
            }
            if (objFog) {
                fogSet = 1;
                gFogFlag = objFog;
                D_80121950 = objFogEnd;
            }
            if (!(anim->flags10 & 0x20) && !EGSDisplayOnScreen(8000, 200))
                continue;
            if (anim->flags10 & 0x40) {
                seOtbl[sortBuffer].org = org + 18;
                D_80121A99 = 18;
            }
            if (anim->flags11 & 0x40) {
                seGetPosition(D_8012333C, anim->frame, &pos);
                D_80123348.x = pos.x;
                D_80123348.y = -pos.y;
                D_80123348.z = pos.z;
                seGetPosition(D_80123368, anim->frame, &pos);
                gPointSourceCount = 2;
                D_80123374.x = pos.x;
                D_80123374.y = -pos.y;
                D_80123374.z = pos.z;
            }
        } else if ((model->flags & 0x40000) ||
                   (camSec == gabeSec && camSec != 666 && camSec != (model->flags & 0x20000))) {
            seOtbl[sortBuffer].org = org + 18;
            D_80121A99 = 18;
        }
        seSetup(anim->frame);
        if (nLights < 31)
            lights[nLights++] = (uint32_t)model->sect;
        onScreen = iegsDisplay_80020F9C(model);
        if (anim->flags10 & 4)
            sect = model->sectAlt;
        else
            sect = model->sect;
        id = model->sect->id;
        if (ident && gFlashlightList) {
            SeNode *n;

            for (n = gFlashlightList; n != 0; n = n->next) {
                SeFl *fl = n->data;

                fl->flags &= ~4;
                if ((fl->flags & 2) && !SeBitTest((uint32_t *)fl->bits, id))
                    fl->flags |= 4;
            }
        }
        if (!(sect->id == 240 && anim->camera != camera) && (ident || onScreen))
            seSortSector(sect, flags, (onScreen || maxDist < tilt) ? seOtbl[sortBuffer].org : 0, anim);
        seOtbl[sortBuffer].org = org;
        if (fogSet) {
            D_80121950 = terrFogEnd;
            gFogFlag = gTerrainFog;
        }
        if (!ident) {
            seSetup(&gEGSIdentityMatrix);
            if (anim->flags11 & 0x40) {
                D_80123348.x = px;
                D_80123348.y = py;
                D_80123348.z = pz;
                D_80123374.x = qx;
                D_80123374.y = qy;
                D_80123374.z = qz;
                gPointSourceCount = nSrc;
            }
        }
    }
    if (camera->index == 0 && (D_80121AA0 & 1)) {
        for (i = 0; i < nLights; i++)
            EGSDisplayRunAnimatedLights(lights[i]);
    }
    /* FORCED: retain the original temporary-register allocation. */
    __asm__ volatile("" : : : "$13", "$14", "$15");
}


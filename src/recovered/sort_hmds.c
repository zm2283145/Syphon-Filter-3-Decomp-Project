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
extern int GobjClampByInfoField2(SfHmdOwner *gobj, int value, int offset);
extern void GsSortOt(SfHmdOT *src, SfHmdOT *dst);
extern void sf_func_80016BD4(SfHmdCamera *camera);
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
                z = GobjClampByInfoField2(owner, z, -1);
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
        sf_func_80016BD4(camera);
    }
}
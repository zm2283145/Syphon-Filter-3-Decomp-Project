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

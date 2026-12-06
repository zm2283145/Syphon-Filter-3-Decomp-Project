#include "sf3/recovered.h"

/* SF3 MAIN 0x80017200 (908 bytes). EGSDisplayRegisterDamage: SF2 prototype SYPHON.MAP name; SF1 retail twin 0x800CCDD0
 * (908 B, opcode shape 1.000). Port of the SF1 Claude match-main round-4 form (SF1 claude-match-main
 * src/recovered/claude_main_r4.c, 2026-12-06): takes the next of the 60 damage decals (gDamagePolyPtr wraps, the pool
 * is re-initialised when D_80121A28 is set), stores owner, UVs and CLUT/tpage of the texture and builds the decal quad
 * around the hit position from two normalised cross products (scaled by 1/512, or 1/256 for owner 666). SF3
 * adaptation: SF3 addresses only (gDamagePolys 0x80124CA0, D_80121A28, InitDamagePolys, OuterProduct12,
 * GTEMath_VectorNormal with the SF3 pointer prototype). Whole function rebuilds byte-exact. */

void EGSDisplayRegisterDamage(void *posPtr, void *dirPtr, void *normalPtr, void *texPtr, void *ownerPtr)
{
    typedef struct SfRdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfRdVec;
    typedef struct SfRdSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfRdSVec;
    typedef struct SfRdPoly {
        SfRdSVec v[4];
        int32_t active;
        void *owner;
        int32_t uv[4];
    } SfRdPoly;
    typedef struct SfRdTex {
        uint8_t pad00[16];
        uint16_t px;
        uint16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        int16_t cy;
    } SfRdTex;
    extern int32_t sfRdPtr __asm__("gDamagePolyPtr");
    extern SfRdPoly sfRdPolys[] __asm__("gDamagePolys");
    extern uint8_t D_80121A28;
    extern void InitDamagePolys(void);
    extern void OuterProduct12(void *v0, void *v1, void *v2);
#define pos ((SfRdVec *)posPtr)
#define dir ((SfRdVec *)dirPtr)
#define normal ((SfRdVec *)normalPtr)
#define tex ((SfRdTex *)texPtr)
#define ownerId ((int32_t)ownerPtr)
    SfRdVec a;
    SfRdVec b;
    SfRdPoly *d;
    int32_t shift;
    int32_t u;
    int32_t w;
    uint16_t py;
    int16_t h;
    int32_t v;
    int32_t t;
    int32_t x;
    int32_t s;
    int32_t tp;

    d = &sfRdPolys[sfRdPtr++];
    shift = 9;
    u = tex->px & 0x3F;
    w = tex->pw * 2 - 1;
    py = tex->py;
    h = tex->ph - 1;
    if (ownerId == 666) {
        shift = 8;
    }
    if (D_80121A28) {
        InitDamagePolys();
        D_80121A28 = 0;
    }
    if (sfRdPtr == 60) {
        sfRdPtr = 0;
    }
    d->active = 1;
    d->owner = ownerPtr;
    t = ((tex->cy << 6) | ((tex->cx >> 4) & 0x3F)) << 16;
    v = py & 0xFF;
    d->uv[0] = t + (v << 8) + u * 2;
    x = ((v + h) << 8) + u * 2;
    tp = ((tex->px & 0x3FF) >> 6) | 0x80;
    s = ((((py >> 4) & 0x10) | tp | ((py & 0x200) * 4)) << 16) + (v << 8) + u * 2
        + (int16_t)w;
    d->uv[2] = x;
    d->uv[3] = x + (int16_t)w;
    d->uv[1] = s;
    OuterProduct12(dir, normal, &a);
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        OuterProduct12(dir, pos, &a);
    }
    GTEMath_VectorNormal((const uint32_t *)&a, (uint32_t *)&a);
    OuterProduct12(&a, dir, &b);
    GTEMath_VectorNormal((const uint32_t *)&b, (uint32_t *)&b);
    a.vx >>= shift;
    a.vy >>= shift;
    a.vz >>= shift;
    b.vx >>= shift;
    b.vy >>= shift;
    b.vz >>= shift;
    d->v[0].vx = pos->vx - a.vx + b.vx;
    d->v[0].vy = -(pos->vy - a.vy + b.vy);
    d->v[0].vz = pos->vz - a.vz + b.vz;
    d->v[1].vx = pos->vx + a.vx + b.vx;
    d->v[1].vy = -(pos->vy + a.vy + b.vy);
    d->v[1].vz = pos->vz + a.vz + b.vz;
    d->v[2].vx = pos->vx + a.vx - b.vx;
    d->v[2].vy = -(pos->vy + a.vy - b.vy);
    d->v[2].vz = pos->vz + a.vz - b.vz;
    d->v[3].vx = pos->vx - a.vx - b.vx;
    d->v[3].vy = -(pos->vy - a.vy - b.vy);
    d->v[3].vz = pos->vz - a.vz - b.vz;
#undef pos
#undef dir
#undef normal
#undef tex
#undef ownerId
}

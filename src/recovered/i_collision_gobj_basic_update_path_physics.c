/* SF3 MAIN 0x80094988 (1484 bytes). iCollisionGobjBasicUpdate_PathPhysics: ported from the SF2 round 27 exact C
 * (Syphon-Filter-2-Decomp-Project 6c20bdf8, SF2 0x80092144); the SF3 routine has the same instruction shape and only
 * relocates the zero-vector global (0x8010D760) and EGSGeometry_VectorAlignAlongPlane. Camera-relative push vector:
 * right/forward axes from the camera matrix scaled by the stick input, projected onto the ground plane, plus the
 * 0xCCCC/0x19998 push strength. The first scaled component is stored through an int pointer to the vector (a plain
 * C type pun); that non-struct store is what lets retail schedule it after the following in->x reload. */
#include <stdint.h>

typedef struct { int32_t x, y, z, pad; } SfP2Vec;
typedef struct { int32_t x, y, z; } SfP2In;
typedef struct { SfP2Vec p; SfP2Vec n; } SfP2Plane;

void iCollisionGobjBasicUpdate_PathPhysics(uint8_t *obj, uint8_t *ctl, uint8_t *st, SfP2In *in)
{
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;

        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bits[word] & mask;
    }
    auto inline void iDot(SfP2Vec *v, SfP2Vec *w, int32_t *out)
    {
        *out = EGSMathFIXMul(v->x, w->x) + EGSMathFIXMul(v->y, w->y) + EGSMathFIXMul(v->z, w->z);
    }
    extern SfP2Vec sf_pathPhysicsBias_8010D760;
    extern void EGSGeometry_VectorAlignAlongPlane(SfP2Vec *v, SfP2Vec *n, SfP2Vec *out);
    SfP2Plane pl;
    SfP2Vec acc;
    SfP2Vec t;
    SfP2Vec right;
    SfP2Vec fwd;
    SfP2Vec u;
    uint8_t *p;
    int16_t *m;
    int32_t d;
    int32_t e;
    int32_t k;
    int32_t sx;
    int32_t sz;

    if (!(*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 2)) {
        goto end;
    }
    acc = sf_pathPhysicsBias_8010D760;
    pl = *(SfP2Plane *)(*(uint8_t **)(ctl + 344) + 120);
    if (*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 0x40000) {
        in->z -= *(int32_t *)(st + 236);
        in->y -= *(int32_t *)(st + 240);
        m = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
        right.x = m[2];
        right.y = m[5];
        right.z = m[8];
        right.y = -right.y;
        fwd.y = 0;
        fwd.z = -right.x;
        fwd.x = right.z;
        if (in->x != 0) {
            *(int32_t *)&t = EGSMathFIXMul(fwd.x, in->x);
            t.y = EGSMathFIXMul(fwd.y, in->x);
            t.z = EGSMathFIXMul(fwd.z, in->x);
            acc.x += t.x;
            acc.y += t.y;
            acc.z += t.z;
        }
        if (in->z != 0) {
            *(int32_t *)&t = EGSMathFIXMul(right.x, in->z);
            t.y = EGSMathFIXMul(right.y, in->z);
            t.z = EGSMathFIXMul(right.z, in->z);
            acc.x += t.x;
            acc.y += t.y;
            acc.z += t.z;
        }
        if (pl.n.y >= 2896) {
            iDot(&acc, &pl.n, &e);
            u.x = EGSMathFIXMul(pl.n.x, e);
            u.y = EGSMathFIXMul(pl.n.y, e);
            u.z = EGSMathFIXMul(pl.n.z, e);
            acc.x -= u.x;
            acc.y -= u.y;
            acc.z -= u.z;
        } else {
            EGSGeometry_VectorAlignAlongPlane(&acc, &pl.n, &acc);
        }
        acc.y += in->y;
    }
    fwd = *(SfP2Vec *)(ctl + 96);
    acc.x += fwd.x;
    acc.y += fwd.y;
    acc.z += fwd.z;
    u = *(SfP2Vec *)(ctl + 112);
    acc.x += u.x;
    acc.y += u.y;
    acc.z += u.z;
    iDot(&acc, &pl.n, &d);
    if (d >= 0) {
        goto end;
    }
    if (*(int32_t *)(st + 240) == 0) {
        if (*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 0x40000) {
            p = *(uint8_t **)(obj + 16);
            if (p[12] == 2 && iBitArrayTestBits((uint32_t *)p, 1) && iBitArrayTestBits((uint32_t *)p, 19)) {
                k = 0x19998;
            } else {
                k = 0xCCCC;
            }
            fwd.x = EGSMathFIXMul(pl.n.x, k);
            fwd.y = EGSMathFIXMul(pl.n.y, k);
            fwd.z = EGSMathFIXMul(pl.n.z, k);
            acc.x += fwd.x;
            acc.y += fwd.y;
            acc.z += fwd.z;
        } else {
            acc.x = EGSMathFIXMul(pl.n.x, d + 0xCCCC);
            acc.y = EGSMathFIXMul(pl.n.y, d + 0xCCCC);
            acc.z = EGSMathFIXMul(pl.n.z, d + 0xCCCC);
        }
    }
    acc.x = -acc.x;
    acc.y = -acc.y;
    acc.z = -acc.z;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 112) += acc.x;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 116) += acc.y;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 120) += acc.z;
end:
    *(int32_t *)(st + 236) = 0;
    *(int32_t *)(st + 240) = 0;
}

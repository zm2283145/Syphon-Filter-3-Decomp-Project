#include "sf3/recovered.h"

void SF3ObjSnowUpdateParticles(int32_t id)
{
    typedef struct { int32_t x, y, z, pad; } SnowVec;
    typedef struct SnowP { int32_t x; int32_t y; int32_t z; uint32_t pad0c; int32_t vx, vy, vz; struct SnowP *next; uint8_t pad20[6]; int16_t h26; uint8_t pad28[0x3C]; int16_t h64; } SnowP;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern uint32_t particleInitFlag;
    extern int32_t rand(void);
    extern void ParticleInitEmitterPoint(SnowVec *v);
    extern void ParticleInitNegativeDirection(SnowVec *v, int32_t a, int32_t b);
    extern SnowP **ParticleInitEffectTexture(int32_t a, int32_t b, int32_t c);
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 31;
            return bits[word] & (1 << shift);
        }
    }
    uint8_t *obj;
    int32_t *m;
    int16_t *h;
    SnowP **e;
    SnowP *p;
    int32_t set;
    SnowVec a;
    SnowVec b;

    obj = (uint8_t *)gGobjArray[id];
    if ((obj == gPlayerInfo || obj == gPlayer2Info) && *(int32_t *)(*(uint8_t **)(obj + 0x20) + 0x21C) != 0)
        return;
    m = **(int32_t ***)(*(uint8_t **)(obj + 8) + 0x18);
    a.x = m[5];
    a.y = m[6];
    a.z = m[7];
    a.y = -a.y + 11;
    h = **(int16_t ***)(*(uint8_t **)(obj + 8) + 0x18);
    b.x = h[2];
    b.y = h[5];
    b.z = h[8];
    b.y = -b.y;
    ParticleInitLifeColorNoInfrared(8, 0x646464);
    ParticleInitEmitterPoint(&a);
    ParticleInitNegativeDirection(&b, 0, 3);
    particleInitFlag = 0;
    e = ParticleInitEffectTexture(6, 100, -1);
    if (e == 0)
        return;
    p = *e;
    set = testBit(*(uint32_t **)(obj + 0x10), 1) != 0;
    b.x = (p->vx >> 3) + (p->vx >> 5);
    b.y = (p->vy >> 3) + (p->vx >> 5);
    b.z = (p->vz >> 3) + (p->vz >> 5);
    while (p != 0) {
        p->vx += b.x;
        p->vy += b.y;
        p->vz += b.z;
        b.x <<= 1;
        b.y <<= 1;
        b.z <<= 1;
        p->x -= p->vx;
        p->z -= p->vz;
        if (!set)
            p->h64 = p->h64 > 1;
        p->h26 = p->h64 - (rand() & 3);
        p = p->next;
    }
    *((uint8_t *)e + 0x2E) = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(obj + 8)) + 20;
}

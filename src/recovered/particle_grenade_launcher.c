#include <stdint.h>

typedef struct SfGlInfo { uint8_t pad_0[42]; uint8_t type; uint8_t pad_2b[31]; int16_t kind; uint8_t pad_4c[0]; } SfGlInfo;
typedef struct SfGlFrame { uint8_t pad_0[4]; int16_t rx; uint8_t pad_6[4]; int16_t ry; uint8_t pad_c[4]; int16_t rz; uint8_t pad_12[2]; int32_t x, y, z; } SfGlFrame;
typedef struct SfGlNode { uint8_t pad_0[12]; SfGlFrame *frame; } SfGlNode;
typedef struct SfGlGobj { uint8_t pad_0[8]; SfGlNode *node; } SfGlGobj;
typedef struct SfGlData { int32_t pos[4]; int32_t dir[3]; int16_t h1c, h1e, h20, h22, h24, h26, h28, h2a; } SfGlData;

typedef struct SfGlPart {
    struct SfGlData *data;
    uint8_t pad_4[4];
    int32_t flags;
    int16_t tx, ty, tz;
    uint8_t pad_12[14];
    int16_t h20, id, h24, pad_26;
    int16_t h28;
    uint8_t pad_2a[5];
    uint8_t steps;
    uint8_t pad_30[4];
    int32_t w34, w38;
    uint8_t pad_3c[16];
} SfGlPart;

extern SfGlInfo *gameObjectsInfo;
extern SfGlGobj **gGobjArray;
extern int16_t menuId_14D4 __asm__("gSysInfo");
extern int16_t ssLinkedGobjB;
extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size);
extern int32_t WeaponGetTip(SfGlGobj *gobj, int32_t *tip);
extern void GTEMath_VectorNormal(int32_t *in, int32_t *out);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);

SfGlPart *ParticleGrenadeLauncher(int32_t id, int32_t *target)
{
    int32_t dir[4];
    int32_t tip[4];
    int32_t rot[4];
    int32_t dist;
    int32_t shift;
    int32_t steps;
    int32_t dshift;
    SfGlPart *particle;
    SfGlData *data;
    SfGlGobj *g;

    dshift = 5;
    if (gameObjectsInfo[id].type == 0x18) {
        SfGlFrame *f =  gGobjArray[id]->node->frame;
        tip[0] = f->x;
        tip[1] = f->y;
        tip[2] = f->z;
        tip[1] = -tip[1];
        dshift = 1;
        shift = 5;
    } else {
        WeaponGetTip(gGobjArray[id], tip);
        shift = 7;
        if (menuId_14D4 == 11 && gameObjectsInfo[id].kind == 0x42) {
            SfGlFrame *f;
            g = gGobjArray[ssLinkedGobjB];
            f = g->node->frame;
            tip[0] = f->x;
            tip[1] = f->y;
            tip[2] = f->z;
            tip[1] = -tip[1];
            f = g->node->frame;
            rot[0] = f->rx;
            rot[1] = f->ry;
            rot[2] = f->rz;
            rot[1] = -rot[1];
            dshift = 8;
            tip[0] += (rot[0] * 139) >> 10;
            tip[1] += (rot[1] * 139) >> 10;
            tip[2] += (rot[2] * 139) >> 10;
        }
    }
    dir[0] = target[0] - tip[0];
    dir[1] = target[1] - tip[1];
    dir[2] = target[2] - tip[2];
    GTEMath_VectorNormal(dir, dir);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, target, &dist);
    steps = dist / (0x1000 >> (12 - shift));
    if (steps <= 0)
        steps = 1;
    dir[0] <<= shift;
    dir[1] <<= shift;
    dir[2] <<= shift;
    particle = (SfGlPart *)ParticlePoolAllocate(1, 0, 76);
    if (particle != 0) {
        register int32_t numerator __asm__("$6");
        register int32_t quotient __asm__("$6");
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        particle->flags = 0x2000000;
        particle->tx = target[0];
        y = target[1];
        __asm__ volatile ("" : "=r"(y) : "0"(y) : "$6");
        numerator = 2048;
        __asm__ ("" : "=r"(numerator) : "0"(numerator));
        particle->ty = y;
        z = target[2];
        __asm__ ("" : "=r"(z) : "0"(z));
        particle->h20 = -1;
        __asm__ volatile ("" : "=r"(steps), "=r"(numerator) : "0"(steps), "1"(numerator) : "memory");
        quotient = numerator / steps;
        __asm__ volatile ("" : "=r"(quotient) : "0"(quotient) : "memory");
        particle->w34 = 6;
        particle->w38 = 5;
        particle->id = id;
        particle->steps = steps;
        particle->h28 = 2;
        particle->tz = z;
        data = particle->data;
        data->pos[0] = tip[0] << 12;
        data->pos[1] = tip[1] << 12;
        data->pos[2] = tip[2] << 12;
        data->dir[0] = dir[0];
        data->dir[1] = dir[1];
        data->dir[2] = dir[2];
        data->h26 = 1;
        particle->h24 = dist >> dshift;
        data->h24 = 0;
        data->h2a = quotient;
    }
    return particle;
}

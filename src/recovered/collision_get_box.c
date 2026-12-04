#include "sf3/recovered.h"

/* CollisionGetBox / CollisionHumanSphere2Cylinder: SYPHON.MAP names (SF2 counterparts at the same position, both 324 bytes; Sphere2Cylinder calls CollisionGetHumanSphereCenter, EGSFrameTransformPoint, CollisionGetBox as in SF2). CollisionGetBox copies the model box, flips Y and swaps min/max Y through the engine's inlined generic swap; the cylinder radius falls back to the largest box extent via a max helper. */

typedef struct SfCollisionBox {
    int32_t min[4];
    int32_t max[4];
} SfCollisionBox;

static inline void iCollisionSwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}



void CollisionGetBox(uint8_t *gobj, SfCollisionBox *box)
{
    *box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 0x10);
    box->min[1] = -box->min[1];
    box->max[1] = -box->max[1];
    iCollisionSwap(&box->min[1], &box->max[1], 4);
}

static inline int32_t iCollisionMax(int32_t a, int32_t b)
{
    if (a < b)
        a = b;
    return a;
}

int32_t CollisionHumanSphere2Cylinder(uint8_t *human, int32_t radius, int32_t cylinder_radius, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    int32_t r;
    int32_t hit = 0;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    if (center.y >= box.min[1] - radius && center.y <= box.max[1] + radius) {
        r = cylinder_radius;
        if (r < 0)
            r = iCollisionMax(iCollisionMax(iCollisionMax(-box.min[0], box.max[0]), -box.min[2]), box.max[2]);
        if (center.x * center.x + center.z * center.z <= (r + radius) * (r + radius))
            hit = 1;
    }    return hit;
}
#include "sf3/recovered.h"

/* CollisionHumanSphere2Box: SYPHON.MAP name by position (after CollisionHumanSphere2Cylinder) with the same SF2 callees. The in-box flag is written through a pointer by an inlined helper, which keeps it in a stack byte as in retail. */

/* CollisionHumanSphere2Box: SYPHON.MAP name by position (after CollisionHumanSphere2Cylinder) with the same SF2
 * callees (CollisionGetHumanSphereCenter, EGSFrameTransformPoint, CollisionGetBox): tests the human sphere center,
 * in the gobj's frame, against the gobj's box grown by radius + extra. */
typedef struct SfCollisionBox {
    int32_t min[4];
    int32_t max[4];
} SfCollisionBox;

extern void CollisionGetBox(uint8_t *gobj, SfCollisionBox *box);

static inline void iCollisionIsPointInBox(int32_t *point, SfCollisionBox *box, int32_t grow, uint8_t *inside)
{
    if (point[0] >= box->min[0] - grow && box->max[0] + grow >= point[0]
        && point[1] >= box->min[1] - grow && box->max[1] + grow >= point[1]
        && point[2] >= box->min[2] - grow && box->max[2] + grow >= point[2]) {
        *inside = 1;
    } else {
        *inside = 0;
    }
}

uint8_t CollisionHumanSphere2Box(uint8_t *human, int32_t radius, int32_t extra, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    uint8_t inside;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    iCollisionIsPointInBox(&center.x, &box, radius + extra, &inside);
    return inside;
}
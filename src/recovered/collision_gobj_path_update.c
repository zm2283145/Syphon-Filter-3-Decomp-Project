#include "sf3/recovered.h"
#include "sf3/movement_position.h"
#include "sf3/path_update.h"

/* iCollisionGobjBasicUpdate_Path: SYPHON.MAP name by position (SF2 prototype 0x8008E424, same 912-byte size). */

/* iCollisionGobjBasicUpdate_Path (SYPHON.MAP name by position: SF2 prototype 0x8008E424, same 912-byte size; it sits
 * between iCollisionGobjBasicUpdate_PathCollision and CollisionGobjBasicUpdate_PathHuman). One path-collision step:
 * refreshes the leg when flagged (0x40), runs the path physics, velocity, plane movement and (for type-3 gobjs) leg
 * collision, moves the gobj, stores the leg height under the gobj at coll+0x106 (clamped to -32767) and, when asked,
 * the projection translation and the low end of a steep leg, then updates the fall state, airborne state and rotation.
 * Field names are authored. */

typedef struct SfPuVec { int32_t x, y, z, pad; } SfPuVec;
typedef struct SfPuLeg {
    uint8_t pad_00[64];
    uint32_t flags_40;
    SfPuVec a_44;
    SfPuVec b_54;
    uint8_t pad_64[296];
    int32_t floor_18c;
} SfPuLeg;
typedef struct SfPuCollision {
    SfPuVec pos_00;
    uint8_t pad_010[242];
    uint8_t type_102;
    uint8_t pad_103[3];
    int16_t floor_106;
    uint8_t pad_108[76];
    SfPuLeg *work_154_unused;
    uint8_t *work_158;
    uint8_t pad_15c[40];
    int32_t busy_184;
} SfPuCollision;
typedef struct SfPuGobj {
    uint8_t pad_00[12];
    SfPuCollision *collision_0c;
} SfPuGobj;

struct PathOwner;
struct PathSegment;
struct SfPmGobj;
struct SfPmCollision;
struct SfPcGobj;
struct SfPcCollision;
struct SfPcLeg;
extern void iCollisionGobjBasicUpdate_PathLegUpdate(void *, struct PathOwner *, struct PathSegment *, uint8_t, SfPathVector *);
extern void iCollisionGobjBasicUpdate_PathPhysics(uint8_t *, uint8_t *, uint8_t *, struct SfPathVector *);
extern void MovementGobjUpdateVelocity(char *gobj, uint8_t a, uint8_t b);
extern void iCollisionGobjBasicUpdate_PathMovement(struct SfPmGobj *, struct SfPmCollision *, uint8_t, int32_t *, int32_t *);
extern void iCollisionGobjBasicUpdate_PathCollision(struct SfPcGobj *, struct SfPcCollision *, struct SfPcLeg *, int32_t *);
extern int32_t iCollisionGobjUpdateFallState(uint8_t *gobj);
extern void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t dist);
extern void iCollisionGobjUpdateRotation(uint8_t *gobj);

void iCollisionGobjBasicUpdate_Path(struct SfPuGobj *gobj, struct SfPuCollision *coll,
                                    SfPathVector *point, SfPathVector *motion, uint8_t project)
{
    int32_t dist;
    uint8_t active;
    uint8_t type;
    SfPuLeg *leg;
    int32_t y;

    type = gobj->collision_0c->type_102;
    active = 0;
    if (gobj->collision_0c->busy_184 == 0)
        active = type != 0;
    leg = (SfPuLeg *)coll->work_158;
    if (leg->flags_40 & 0x40)
        iCollisionGobjBasicUpdate_PathLegUpdate(gobj, (struct PathOwner *)coll, (struct PathSegment *)leg,
                                                active, point);
    iCollisionGobjBasicUpdate_PathPhysics((uint8_t *)gobj, (uint8_t *)coll, (uint8_t *)leg, motion);
    MovementGobjUpdateVelocity((char *)gobj, 1, 0);
    iCollisionGobjBasicUpdate_PathMovement((struct SfPmGobj *)gobj, (struct SfPmCollision *)coll, active, &point->vx, &dist);
    leg->flags_40 &= ~4;
    if (active && type == 3)
        iCollisionGobjBasicUpdate_PathCollision((struct SfPcGobj *)gobj, (struct SfPcCollision *)coll,
                                                (struct SfPcLeg *)leg, &point->vx);
    MovementGobjUpdatePosition((uint8_t *)gobj, 1, 0);
    {
    SfPuVec a;
    SfPuVec b;
    SfPuVec end;
    SfPuVec normal;
    SfPuVec pos;
    SfPuVec delta;
    uint8_t *work;

    a = leg->a_44;
    b = leg->b_54;
    work = coll->work_158;
    end = *(SfPuVec *)(work + 120);
    (void)end; /* Retail copies the endpoint but uses only the normal below. */
    normal = *(SfPuVec *)(work + 136);
    pos = gobj->collision_0c->pos_00;
    delta.x = (int32_t)((uint32_t)b.x - a.x);
    delta.y = (int32_t)((uint32_t)b.y - a.y);
    delta.z = (int32_t)((uint32_t)b.z - a.z);
    if (delta.x == 0 && delta.z == 0) {
        y = a.y;
        if (b.y < y)
            y = b.y;
    } else {
        if (__builtin_abs(delta.x) > __builtin_abs(delta.z))
            y = (int32_t)((uint32_t)a.y + (int32_t)(delta.y * ((uint32_t)pos.x - a.x)) / delta.x);
        else
            y = (int32_t)((uint32_t)a.y + (int32_t)(delta.y * ((uint32_t)pos.z - a.z)) / delta.z);
    }
    if (y < -32767)
        y = -32767;
    gobj->collision_0c->floor_106 = y;
    if (project) {
        ShadowCalculateProjectionMatrixTranslation((uint8_t *)gobj, (uint8_t *)leg + 372);
        if (normal.y < 2896) {
            y = a.y;
            if (b.y < y)
                y = b.y;
            leg->floor_18c = y;
        }
    }
    }
    iCollisionGobjUpdateFallState((uint8_t *)gobj);
    iCollisionGobjBasicUpdateInAir((uint8_t *)gobj, dist);
    iCollisionGobjUpdateRotation((uint8_t *)gobj);
}
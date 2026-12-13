#include <stdint.h>

typedef struct {
    int32_t x, y, z, pad;
} Vec;

typedef struct {
    uint8_t reserved[12];
    int32_t *frame;
} TargetAnim;

typedef struct {
    uint8_t reserved[32];
    Vec position;
} TargetMotion;

typedef struct {
    uint8_t flags;
    uint8_t reserved1;
    uint16_t id;
    uint8_t reserved2[4];
    TargetAnim *anim;
    TargetMotion *motion;
    uint8_t reserved3[23];
    uint8_t controls;
} TargetObject;

extern uint32_t gExeTick;
extern int32_t gExploDir[];
extern uint8_t *ParticleExplosion(int32_t, int32_t *, int32_t, int32_t, int32_t);
extern int MovementRemoveGobj(TargetObject *);

void SF3ObjTgtCheckFall(TargetObject *object, uint8_t *settled)
{
    TargetObject *target = object;
    Vec position;
    volatile Vec small;
    volatile Vec large;
    TargetAnim *anim;
    int32_t *frame;
    int32_t *effectPosition;
    int32_t owner;
    int32_t direction;
    int32_t height;
    int32_t depth;
    uint32_t tick = gExeTick;
    uint32_t id;

    id = target->id;
    if ((tick & 3) == (id & 3)) {
        anim = target->anim;
        owner = -1;
        frame = anim->frame;
        effectPosition = (int32_t *)&small;
        direction = (int32_t)(uintptr_t)gExploDir;
        small.x = frame[5];
        height = frame[6];
        small.y = height;
        depth = frame[7];
        small.y = -height;
        small.z = depth;
        ParticleExplosion(owner, effectPosition, direction, 2048, 0);
    }
    position = target->motion->position;
    owner = -1;
    if (position.y <= 0) {
        uint8_t flags;
        uint8_t controls;

        anim = target->anim;
        frame = anim->frame;
        effectPosition = (int32_t *)&large;
        direction = (int32_t)(uintptr_t)gExploDir;
        large.x = frame[5];
        height = frame[6];
        large.y = height;
        depth = frame[7];
        large.y = -height;
        large.z = depth;
        ParticleExplosion(owner, effectPosition, direction, 4096, 0);
        MovementRemoveGobj(target);
        controls = target->controls;
        flags = target->flags;
        target->controls = controls | 2;
        target->flags = flags & ~8;
        *settled = 1;
    }
}

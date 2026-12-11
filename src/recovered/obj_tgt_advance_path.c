#include <stdint.h>

typedef struct {
    uint8_t reserved[12];
    int32_t *frame;
} TargetAnim;

typedef struct {
    uint8_t flags;
    uint8_t reserved1;
    uint16_t id;
    uint8_t reserved2[4];
    TargetAnim *anim;
    uint8_t reserved3[27];
    uint8_t controls;
} TargetObject;

extern uint32_t gExeTick;
extern int32_t gExploDir[];
extern uint8_t pathContext[];
extern void ParticleExplosion(int32_t, int32_t *, int32_t *, int32_t, int32_t);
extern int32_t PathHandleEx(TargetObject *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);

void SF3ObjTgtAdvancePath(TargetObject *target, uint8_t *settled)
{
    volatile int32_t position[4];
    register TargetAnim *anim __asm__("$2");
    register int32_t *frame __asm__("$3");
    register int32_t *effectPosition __asm__("$5");
    register int32_t owner __asm__("$4");
    register int32_t *direction __asm__("$6");
    register int32_t height __asm__("$2");
    int32_t depth;
    register uint32_t tick __asm__("$3") = gExeTick;
    uint32_t id = target->id;

    if ((tick & 3) == (id & 3)) {
        anim = target->anim;
        __asm__ ("" : "=r"(anim) : "0"(anim));
        owner = -1;
        frame = anim->frame;
        __asm__ ("" : "=r"(owner), "=r"(frame) : "0"(owner), "1"(frame));
        effectPosition = (int32_t *)position;
        __asm__ ("" : "=r"(effectPosition) : "0"(effectPosition));
        direction = gExploDir;
        position[0] = frame[5];
        height = frame[6];
        position[1] = height;
        depth = frame[7];
        position[1] = -height;
        position[2] = depth;
        ParticleExplosion(owner, effectPosition, direction, 2048, 0);
    }
    PathHandleEx(target, (int32_t)(uintptr_t)pathContext, 4, 0, -1, -1, settled);
    if (*settled) {
        uint8_t flags = target->flags;
        uint8_t controls = target->controls;
        target->flags = flags & ~8;
        target->controls = controls | 2;
    }
}

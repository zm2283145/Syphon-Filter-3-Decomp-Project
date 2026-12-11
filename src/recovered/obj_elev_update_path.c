#include <stdint.h>

typedef union {
    uint32_t flagsWord;
    struct {
        uint8_t flags, counter;
        int16_t id;
        uint32_t tick;
        uint8_t *animation;
    } state;
} Elevator;

extern int32_t PathHandleEx(Elevator *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SF3ObjElevClearFlagTwo(Elevator *, int32_t);
extern void SF3ObjElevSetFlagTwo(Elevator *, int32_t);
extern void SF3ObjElevChangeSong(Elevator *, int32_t, int32_t);
extern uint32_t gExeTick;
extern uint8_t pathContext[];

void SF3ObjElevUpdatePath(Elevator *lift, int32_t event, int32_t argument, int32_t actor)
{
    uint8_t arrived;
    if (!(lift->state.flags & 8))
        return;
    PathHandleEx(lift, (int32_t)(uintptr_t)pathContext, 1, 0, -1, -1, &arrived);
    if (!arrived) {
        int32_t ready;
        SysPostMessage(9, 4, actor, lift->state.id, 0, 0, 0, 0);
        ready = lift->state.tick >= gExeTick;
        __asm__ ("" : "=r"(ready) : "0"(ready));
        if (!ready) {
            if (lift->state.flags & 2)
                SF3ObjElevClearFlagTwo(lift, actor);
        } else if (!(lift->flagsWord & 0x82)) {
            SF3ObjElevSetFlagTwo(lift, actor);
        }
        return;
    }

    SF3ObjElevClearFlagTwo(lift, actor);
    lift->state.animation[0xa] &= 0xbf;
    lift->state.flags &= 0x77;
    SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)lift->state.id | 0x150000, 0, 0, 0);
    SF3ObjElevChangeSong(lift, event, argument);
}

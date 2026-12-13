#include <stdint.h>

typedef struct {
    uint8_t unused;
    uint8_t flags;
    int16_t objectId;
    int32_t eventTick;
} AfricaTrigger;

typedef struct {
    uint8_t prefix[48];
    int32_t nextTrigger;
    uint8_t suffix[24];
} AfricaObjectInfo;

extern int32_t africaTriggerCount, africaSmokeActive, gExeTick;
extern AfricaObjectInfo *africaObjectInfo;
extern AfricaTrigger **africaObjects;
extern int32_t PathGetVelocity(AfricaTrigger *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3FOG_Africa2TriggerChain(AfricaTrigger *trigger)
{
    AfricaTrigger *start = trigger;
    int32_t next, tick;

    if (africaSmokeActive)
        return;
    tick = gExeTick;
    trigger->eventTick = tick;
    SysPostMessage(9, 4, trigger->objectId, trigger->objectId, 0, 0, 0, 0);
    africaTriggerCount = 1;
    next = africaObjectInfo[trigger->objectId].nextTrigger;
    while (next != -1) {
        int32_t delay;

        trigger = africaObjects[next];
        if (trigger->flags & 128) {
            delay = PathGetVelocity(trigger);
            goto advance_tick;
        }
        delay = 10;
advance_tick:
        tick += delay;
        trigger->eventTick = tick;
        SysPostMessage(9, 4, start->objectId, next, 0, 0, 0, 0);
        next = africaObjectInfo[trigger->objectId].nextTrigger;
        africaTriggerCount++;
    }
}

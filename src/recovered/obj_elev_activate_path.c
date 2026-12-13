#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
    uint8_t reserved2;
    int32_t *frame;
} ElevatorAnim;

typedef struct {
    uint8_t flags;
    uint8_t reserved[7];
    ElevatorAnim *animation;
} Elevator;

extern void SF3ObjElevSetFlagTwo(Elevator *, int32_t);
extern void SF3ObjElevBeginPath(Elevator *, int32_t, int32_t, int32_t);

void SF3ObjElevActivatePath(Elevator *lift, int32_t event, int32_t argument, int32_t actor)
{
    Elevator *object = lift;
    Elevator *incomingObject = lift;
    int32_t recipient;
    int32_t incomingActor = actor;
    int32_t savedEvent = event;
    int32_t savedArgument = argument;
    ElevatorAnim *anim;
    uint8_t flags;
    Elevator *forwardObject;
    int32_t forwardEvent;
    int32_t forwardArgument;
    int32_t forwardActor;

    recipient = incomingActor;
    SF3ObjElevSetFlagTwo(incomingObject, recipient);
    forwardObject = object;
    forwardEvent = savedEvent;
    anim = object->animation;
    forwardArgument = savedArgument;
    flags = anim->flags;
    forwardActor = recipient;
    anim->flags = flags | 0x40;
    SF3ObjElevBeginPath(forwardObject, forwardEvent, forwardArgument, forwardActor);
}

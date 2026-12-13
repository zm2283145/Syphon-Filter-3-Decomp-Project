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

extern void SF3ObjElevStartSongs(int32_t, int32_t, int32_t);
extern void SF3ObjElevUpdatePath(Elevator *, int32_t, int32_t, int32_t);

void SF3ObjElevBeginPath(Elevator *lift, int32_t event, int32_t argument, int32_t actor)
{
    struct {
        volatile int32_t x, y;
        int32_t z, pad;
    } position;
    Elevator *object = lift;
    Elevator *incomingObject = lift;
    int32_t savedEvent = event;
    int32_t incomingEvent = event;
    int32_t savedArgument = argument;
    int32_t incomingArgument = argument;
    int32_t incomingActor = actor;
    int32_t savedActor;
    ElevatorAnim *anim;
    int32_t *frame;
    int32_t height;
    int32_t depth;
    Elevator *forwardObject;
    int32_t forwardEvent;
    int32_t forwardArgument;
    int32_t forwardActor;

    anim = object->animation;
    savedActor = incomingActor;
    frame = anim->frame;
    position.x = frame[5];
    height = frame[6];
    position.y = height;
    depth = frame[7];
    position.y = -height;
    position.z = depth;
    SF3ObjElevStartSongs((int32_t)(uintptr_t)incomingObject, incomingEvent, incomingArgument);
    forwardObject = object;
    forwardEvent = savedEvent;
    forwardArgument = savedArgument;
    forwardActor = savedActor;
    forwardObject->flags |= 8;
    SF3ObjElevUpdatePath(forwardObject, forwardEvent, forwardArgument, forwardActor);
}

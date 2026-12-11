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
    register Elevator *object __asm__("$16") = lift;
    register Elevator *incomingObject __asm__("$4") = lift;
    register int32_t savedEvent __asm__("$17") = event;
    register int32_t incomingEvent __asm__("$5") = event;
    register int32_t savedArgument __asm__("$18") = argument;
    register int32_t incomingArgument __asm__("$6") = argument;
    register int32_t incomingActor __asm__("$7") = actor;
    register int32_t savedActor __asm__("$19");
    register ElevatorAnim *anim __asm__("$2");
    register int32_t *frame __asm__("$3");
    register int32_t height __asm__("$2");
    int32_t depth;
    register Elevator *forwardObject __asm__("$4");
    register int32_t forwardEvent __asm__("$5");
    register int32_t forwardArgument __asm__("$6");
    register int32_t forwardActor __asm__("$7");
    __asm__ ("" : "=r"(savedEvent), "=r"(object), "=r"(incomingObject), "=r"(incomingEvent)
                : "0"(savedEvent), "1"(object), "2"(incomingObject), "3"(incomingEvent));
    __asm__ volatile ("" : "=r"(savedArgument), "=r"(incomingArgument)
                      : "0"(savedArgument), "1"(incomingArgument) : "memory");
    anim = object->animation;
    __asm__ ("" : "=r"(anim), "=r"(incomingActor) : "0"(anim), "1"(incomingActor));
    savedActor = incomingActor;
    __asm__ ("" : "=r"(savedActor), "=r"(anim) : "0"(savedActor), "1"(anim));
    frame = anim->frame;
    position.x = frame[5];
    height = frame[6];
    position.y = height;
    depth = frame[7];
    position.y = -height;
    position.z = depth;
    SF3ObjElevStartSongs((int32_t)(uintptr_t)incomingObject, incomingEvent, incomingArgument);
    __asm__ volatile ("" : : "m"(position.z));
    forwardObject = object;
    forwardEvent = savedEvent;
    forwardArgument = savedArgument;
    forwardActor = savedActor;
    __asm__ ("" : "=r"(forwardObject), "=r"(forwardEvent), "=r"(forwardArgument)
                : "0"(forwardObject), "1"(forwardEvent), "2"(forwardArgument));
    forwardObject->flags |= 8;
    SF3ObjElevUpdatePath(forwardObject, forwardEvent, forwardArgument, forwardActor);
}

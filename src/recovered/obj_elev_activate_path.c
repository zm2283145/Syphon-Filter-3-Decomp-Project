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
    register Elevator *object __asm__("$16") = lift;
    register Elevator *incomingObject __asm__("$4") = lift;
    register int32_t recipient __asm__("$17");
    register int32_t incomingActor __asm__("$7") = actor;
    register int32_t savedEvent __asm__("$18") = event;
    register int32_t savedArgument __asm__("$19") = argument;
    register ElevatorAnim *anim __asm__("$3");
    register uint8_t flags __asm__("$2");
    register Elevator *forwardObject __asm__("$4");
    register int32_t forwardEvent __asm__("$5");
    register int32_t forwardArgument __asm__("$6");
    register int32_t forwardActor __asm__("$7");
    __asm__ ("" : "=r"(object) : "0"(object));
    __asm__ ("" : "=r"(savedEvent) : "0"(savedEvent), "r"(object));
    __asm__ ("" : "=r"(savedArgument), "=r"(incomingActor)
                : "0"(savedArgument), "1"(incomingActor), "r"(savedEvent));
    recipient = incomingActor;
    __asm__ ("" : "=r"(recipient), "=r"(incomingObject)
                : "0"(recipient), "1"(incomingObject), "r"(savedArgument));
    SF3ObjElevSetFlagTwo(incomingObject, recipient);
    forwardObject = object;
    forwardEvent = savedEvent;
    __asm__ ("" : "=r"(forwardObject), "=r"(forwardEvent) : "0"(forwardObject), "1"(forwardEvent));
    anim = object->animation;
    __asm__ ("" : "=r"(anim), "=r"(savedArgument) : "0"(anim), "1"(savedArgument));
    forwardArgument = savedArgument;
    __asm__ ("" : "=r"(forwardArgument), "=r"(anim) : "0"(forwardArgument), "1"(anim));
    flags = anim->flags;
    __asm__ ("" : "=r"(flags), "=r"(recipient) : "0"(flags), "1"(recipient));
    forwardActor = recipient;
    __asm__ ("" : "=r"(flags), "=r"(forwardActor) : "0"(flags), "1"(forwardActor), "r"(forwardArgument));
    anim->flags = flags | 0x40;
    SF3ObjElevBeginPath(forwardObject, forwardEvent, forwardArgument, forwardActor);
}

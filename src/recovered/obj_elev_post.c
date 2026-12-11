#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t pad01;
    int16_t id;
} ElevatorObject;

extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjElevClearFlagTwo(ElevatorObject *object, int32_t recipient)
{
    SysPostMessage(36, 5, object->id, recipient, 0, 0, 0, 0);
    object->flags &= (uint8_t)~2;
}

void SF3ObjElevSetFlagTwo(ElevatorObject *object, int32_t recipient)
{
    SysPostMessage(35, 5, object->id, recipient, 0, 0, 0, 0);
    object->flags |= 2;
}

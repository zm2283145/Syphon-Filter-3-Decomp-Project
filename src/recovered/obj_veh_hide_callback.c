#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
} VehicleObject;

extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjVehHideCallback(VehicleObject *object)
{
    int32_t id = object->id;

    object->flags &= (uint8_t)~32;
    SysPostMessage(16, 2, id, id, 0, 0, 0, 0);
}

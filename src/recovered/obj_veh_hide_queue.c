#include <stdint.h>

/* The native BNR dispatcher supplies the module base in S7. */
register const uint8_t *module __asm__("$23");

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

extern void ObjectVehicleAnimDisplayState(VehicleObject *, int32_t);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SysExeTickQueueTimer(const void *, uint32_t, void *);

void SF3ObjVehHideAndQueue(VehicleObject *object, uint32_t flags)
{
    if (flags & 4) {
        register const uint8_t *callback __asm__("$4");
        ObjectVehicleAnimDisplayState(object, 0);
        SysPostMessage(23, 2, object->id, object->id, 0, 0, 0, 0);
        callback = module;
        __asm__("" : "=r"(callback) : "0"(callback));
        SysExeTickQueueTimer(callback + 0x13c8, 4, object);
    }
}

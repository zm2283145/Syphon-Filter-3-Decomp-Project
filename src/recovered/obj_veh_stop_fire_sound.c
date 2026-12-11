#include <stdint.h>

typedef struct {
    uint8_t reserved[38];
    uint8_t kind;
} VehicleObject;

extern int32_t SF3ObjVehDisableFire(VehicleObject *, int32_t);
extern void ObjectSmallFireSndStop(VehicleObject *);
extern void ObjectMedFireSndStop(VehicleObject *);

void SF3ObjVehStopFireSound(VehicleObject *object)
{
    register VehicleObject *vehicle __asm__("$16") = object;
    uint8_t kind;

    __asm__ ("" : "=r"(vehicle) : "0"(vehicle));
    if ((uint8_t)SF3ObjVehDisableFire(object, 2)) {
        kind = vehicle->kind;
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(vehicle);
            else
                ObjectMedFireSndStop(vehicle);
        }
    }
}

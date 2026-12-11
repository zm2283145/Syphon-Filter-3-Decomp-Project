#include <stdint.h>

typedef struct {
    uint8_t reserved[38];
    uint8_t kind;
} VehicleObject;

extern uint8_t SF3ObjVehEnableFire(uint8_t *, int32_t);
extern void ObjectSmallFireSndStart(VehicleObject *);
extern void ObjectMedFireSndStart(VehicleObject *);

void SF3ObjVehStartFireSound(VehicleObject *object)
{
    register VehicleObject *vehicle __asm__("$16") = object;
    uint8_t kind;

    __asm__ ("" : "=r"(vehicle) : "0"(vehicle));
    if (SF3ObjVehEnableFire((uint8_t *)object, 2)) {
        kind = vehicle->kind;
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(vehicle);
            else
                ObjectMedFireSndStart(vehicle);
        }
    }
}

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
    uint8_t kind;

    if ((uint8_t)SF3ObjVehDisableFire(object, 2)) {
        kind = object->kind;
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(object);
            else
                ObjectMedFireSndStop(object);
        }
    }
}

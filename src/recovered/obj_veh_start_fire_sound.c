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
    uint8_t kind;

    if (SF3ObjVehEnableFire((uint8_t *)object, 2)) {
        kind = object->kind;
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(object);
            else
                ObjectMedFireSndStart(object);
        }
    }
}

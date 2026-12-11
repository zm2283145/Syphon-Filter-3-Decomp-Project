#include <stdint.h>

typedef struct {
    uint8_t pad00[8];
    int16_t field08;
} VehicleLink;

typedef struct VehicleReadModeObject {
    uint8_t pad00[4];
    uint32_t flags;
    uint8_t pad08[16];
    VehicleLink *link;
} VehicleObject;

int32_t SF3ObjVehReadMode(const VehicleObject *object, int32_t raw)
{
    int32_t mode = (object->flags & 0xf000) >> 12;

    if (!raw && object->link->field08 > 0 && mode >= 2)
        mode = 1;
    return mode;
}

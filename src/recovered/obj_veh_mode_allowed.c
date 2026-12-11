#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

typedef struct {
    uint8_t reserved[74];
    int16_t link;
} ObjectRecord;

extern const ObjectRecord *gameObjectsInfo;

uint8_t SF3ObjVehModeAllowed(const VehicleObject *object, int mode)
{
    int allowed = 0;

    if (mode == 37 || mode == 44 ||
        ((unsigned)mode - 32 < 2 && gameObjectsInfo[object->id].link == 0))
        allowed = 1;
    return allowed;
}

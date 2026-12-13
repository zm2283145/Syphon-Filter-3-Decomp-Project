#include <stdint.h>

typedef struct {
    uint8_t pad00[10];
    uint8_t flags;
} VehicleDisplay;

typedef struct {
    uint8_t pad00[4];
    uint32_t flags;
    VehicleDisplay *display;
} VehicleObject;

extern void EGSAnimShowDetailDef(VehicleDisplay *display);

void SF3ObjVehSetDisplayMode(VehicleObject *object, uint32_t mode)
{
    uint32_t flags = object->flags;
    VehicleDisplay *display = object->display;

    object->flags = (flags & ~0xf00u) | ((mode << 8) & 0xf00u);
    if (display->flags & 8)
        EGSAnimShowDetailDef(display);
}

#include <stdint.h>

typedef struct {
    int32_t axes[4];
} Position;

typedef struct {
    uint8_t reserved[8];
    int16_t health;
} VehicleDamageState;

typedef struct {
    uint8_t reserved[12];
    const Position *position;
    uint8_t reserved2[8];
    const VehicleDamageState *damage;
} VehicleObject;

extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *, const int32_t *, int32_t *);
extern void DamageGOBJDestroy(void *, void *, int16_t);

void SF3ObjVehDestroyNearby(VehicleObject *vehicle, void *owner, const int32_t *position)
{
    Position origin = *vehicle->position;
    int32_t distance;

    EGSGeometry_GetFuzzyDistancePoint2Point(origin.axes, position, &distance);
    if (distance <= 640 && vehicle->damage->health > 0)
        DamageGOBJDestroy(vehicle, owner, 18);
}

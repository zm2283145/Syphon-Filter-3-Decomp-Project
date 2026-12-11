#include <stdint.h>

typedef struct {
    int32_t axes[4];
} Position;

typedef struct {
    uint8_t reserved[8];
    int16_t health;
} PlayerVitals;

typedef struct {
    uint8_t reserved[2];
    int16_t id;
    uint8_t reserved2[8];
    const Position *position;
    uint8_t reserved3[8];
    const PlayerVitals *vitals;
} PlayerObject;

extern uint8_t playerOnFireFlag __asm__("D_801223DC");
extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *, int32_t *, int32_t *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjVehPostNearby(const PlayerObject *player, int32_t *position, uint32_t range)
{
    Position origin = *player->position;
    int32_t distance;

    EGSGeometry_GetFuzzyXZDistancePoint2Point(position, origin.axes, &distance);
    if ((uint32_t)distance < range && player->vitals->health > 0 && !playerOnFireFlag)
        SysPostMessage(12, 4, 666, player->id, 0, 0, 0, 0);
}

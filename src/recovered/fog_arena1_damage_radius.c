#include <stdint.h>

typedef struct { int32_t x, y, z, pad; } ArenaVector;
typedef struct { uint8_t opaque[20]; int32_t x, y, z; } ArenaTransform;
typedef struct { uint8_t opaque[12]; ArenaTransform *transform; } ArenaModel;

typedef struct {
    uint8_t opaque00[2];
    int16_t id;
    uint8_t opaque04[4];
    ArenaModel *model;
    uint8_t opaque0c[12];
    int16_t *health;
    uint8_t opaque1c[8];
    uint32_t flags;
} ArenaObject;

typedef struct { ArenaObject *actor; uint8_t opaque[1424]; } ArenaPlayer;

typedef struct {
    uint32_t flags, distance, kind;
    uint8_t opaque0c[60];
    uint16_t *owner;
} ArenaHit;

typedef struct {
    ArenaVector *from, *to;
    int32_t fromID, toID;
    uint8_t opaque10[12];
    uint8_t *clear;
    void *point, *normal, *info, *window, *windowInfo;
} ArenaRequest;

extern ArenaObject **gGobjArray;
extern ArenaVector arenaDamageOrigin;
extern ArenaPlayer gPlayerInfo[];
extern ArenaHit *losHitsSorted[];
extern uint32_t losSortedCount;
extern int16_t losMaxDistance;
extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *, const int32_t *, int32_t *);
extern int32_t _LOSPoint2Point(void *);
extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);

/* ARENA1 +0xD30. DamageExplosion selects this routine in multiplayer.
 * The actor transform uses the opposite Y axis to the distance and LOS routines. */
void MultiPlayerDamageRadius(int16_t owner, int32_t *position, int32_t damage,
                             int32_t inner, int32_t outer, int32_t type, int32_t flags)
{
    ArenaVector origin, point;
    int32_t distance[2];
    ArenaRequest request;
    uint8_t clear[8];
    int i;
    ArenaObject *source = gGobjArray[owner];

    if (!position) {
        ArenaTransform *transform = source->model->transform;
        origin.x = transform->x;
        origin.y = transform->y;
        origin.z = transform->z;
        origin.y = -origin.y;
    } else {
        origin = *(ArenaVector *)position;
    }
    arenaDamageOrigin.x = origin.x;
    arenaDamageOrigin.y = origin.y;
    arenaDamageOrigin.z = origin.z;

    for (i = 0; i < 2; ++i) {
        ArenaObject *player = gPlayerInfo[i].actor;
        uint8_t blocked;
        uint32_t j;

        if (player->health[4] <= 0)
            continue;
        {
            ArenaTransform *transform = player->model->transform;
            point.x = transform->x;
            point.y = transform->y;
            point.z = transform->z;
            point.y = -point.y;
        }
        EGSGeometry_GetFuzzyDistancePoint2Point(&point.x, &origin.x, distance);
        if (distance[0] <= 0)
            distance[0] = 1;
        if (distance[0] > outer)
            continue;

        blocked = 0;
        clear[0] = 0;
        request.from = &point;
        request.to = &origin;
        request.fromID = 0;
        request.toID = 0;
        request.clear = clear;
        request.point = 0;
        request.normal = 0;
        request.info = 0;
        request.window = 0;
        request.windowInfo = 0;
        _LOSPoint2Point(&request);

        for (j = 0; j < losSortedCount; ++j) {
            ArenaHit *hit = losHitsSorted[j];
            int32_t id;

            if (hit->distance > (uint32_t)losMaxDistance)
                break;
            if (!hit->kind) {
                blocked = 1;
                break;
            }
            id = hit && hit->kind - 1 < 2 ? hit->owner[10] & 0x3ff : -1;
            if (id != -1) {
                uint32_t material = gGobjArray[id]->flags & 0xff0010;
#ifdef SF_PS1_MATCHING
                __asm__("" : "=r"(material) : "0"(material));
#endif
                if (material == 0x80000) {
                    blocked = 1;
                    break;
                }
            }
        }
        if (!blocked) {
            if (distance[0] <= inner) {
                DamageGOBJ(-1, owner, player->id, damage, type);
            } else {
                int32_t scaled = damage * (outer - distance[0]) / (outer - inner);
                int32_t amount = 1;
                if (scaled > amount)
                    amount = scaled;
                DamageGOBJ(-1, owner, player->id, amount, type);
            }
        }
    }
}

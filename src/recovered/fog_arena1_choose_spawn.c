#include <stdint.h>

typedef struct {
    uint8_t reserved[42];
    uint8_t category;
    uint8_t gap[5];
    int32_t owner;
    uint8_t tail[24];
} ArenaSpawnObject;

typedef struct { int32_t word[4]; } ArenaPoint;
typedef struct { uint8_t reserved[12]; ArenaPoint *position; } ArenaActorPosition;

extern int32_t gLevelGameObjCount;
extern uint8_t *gameObjectsInfo;
extern int32_t sf3_fog_arena1_word_1190;
extern void ObjectIDGetPosition(int16_t id, int32_t *position);
extern int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *distance);
extern void ObjectTeleportPlayer(uint8_t *actor, int32_t id, int32_t sector, uint8_t zoom);

#ifdef SF_PS1_MATCHING
#define ARENA_REG(reg) __asm__(reg)
#define KEEP_ARENA_VALUE(value) __asm__("" : "=r"(value) : "0"(value))
#else
#define ARENA_REG(reg)
#define KEEP_ARENA_VALUE(value) ((void)(value))
#endif

void SF3FOG_Arena1ChooseSpawn(uint8_t *player, const void *otherPlayer, int32_t unusedFirstPlayer)
{
    const ArenaActorPosition *opponent = otherPlayer;
    int32_t candidates[20];
    ArenaPoint origin, position;
    /* The distance output begins at sp+0x80. Saved registers begin at sp+0x98. */
    struct { int32_t distance; uint8_t unused[20]; } result;
    int32_t count = 0, index = 0;
    int32_t total, bestScore, excess, score, distance;
    register int32_t chosen ARENA_REG("$18");
    ArenaSpawnObject *info;
    int32_t *write, *read;

    origin = *opponent->position;
    total = gLevelGameObjCount;
    if (total > 0) {
        register int32_t spawnCategory ARENA_REG("$9") = 91;
        int32_t unowned = -1;
        register int32_t limit ARENA_REG("$5");
        limit = total;
        info = (ArenaSpawnObject *)gameObjectsInfo;
        write = candidates;
        do {
            KEEP_ARENA_VALUE(info);
            if (info->category == 0 || (info->category == spawnCategory && info->owner == unowned)) {
                *write++ = index;
                ++count;
            }
            ++index;
            ++info;
        } while (index < limit);
    }

    bestScore = 0;
    chosen = 0;
    if (count > 0) {
        ArenaPoint *candidatePosition = &position;
        int32_t *begin = candidates;
        KEEP_ARENA_VALUE(candidatePosition);
        read = candidates;
        do {
            ObjectIDGetPosition((int16_t)*read, candidatePosition->word);
            EGSGeometry_GetFuzzyXZDistancePoint2Point(origin.word, candidatePosition->word, &result.distance);
            distance = result.distance;
            excess = 0;
            if (distance > 1600)
                excess = distance - 1600;
#ifdef SF_PS1_MATCHING
            /* The native code computes this threshold but scores the full distance. */
            __asm__("" : : "r"(excess));
#else
            (void)excess;
#endif
            score = sf3_fog_arena1_word_1190 == *read ? 0 : (int32_t)((uint32_t)distance * 100u);
            score = (int32_t)((uint32_t)score + (uint32_t)result.distance);
            if (bestScore < score) {
                bestScore = score;
                chosen = *read;
            }
            KEEP_ARENA_VALUE(count);
            ++read;
        } while ((int32_t)(uintptr_t)read < 4 * count + (int32_t)(uintptr_t)begin);
    }
    ObjectTeleportPlayer(player, chosen, 666, 1);
    sf3_fog_arena1_word_1190 = chosen;
}

/* NPCGenerate: spawns an NPC from generator `id` when the active count is below the level and generator limits.
 * Picks a free gobj slot and a path point (forced when the generator flag 0x4000 is set, the tick is under 100,
 * or the single-point path is near the player); rejects on-screen spawn points close to the player; on
 * NPCCreateGenerator success records generatedID/generatedIDTick and the genData slot. Name from the SF2
 * prototype SYPHON.MAP (0x8007CAAC). */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz; } Vec3;
typedef struct { int16_t x, y, z; } SVec3;
typedef struct {
    uint32_t flags;
    uint8_t b4, b5, b6, b7;
    SVec3 **points;
    int32_t pad;
} SpawnZone;
typedef struct { uint8_t zone, point, variant, pad; } SpawnSlot;
typedef struct { uint8_t pad[0xE]; int16_t dist; } NpcAI;
typedef struct { uint8_t pad[0x1C]; NpcAI *ai; } NpcGobj;

extern NpcGobj **gGobjArray;
extern SpawnZone *generatorInfo;
extern uint32_t gExeTick;
extern uint8_t *gLevData;
extern uint32_t generatedIDTick;
extern int16_t generatedID;
extern int16_t generatorSlotID;
extern uint8_t NPCNumActive;
extern uint8_t *gPlayerInfo;
extern Vec3 D_801369F8;
extern Vec3 D_80136A08;
extern Vec3 pcPos;
extern SpawnSlot genData[];

extern void EGSDisplayTransformWorldPointToScreen(Vec3 *pos, int32_t a, Vec3 *out);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(Vec3 *a, Vec3 *b, int32_t *out);
extern int32_t NPCFindGobjIDForGenerator(int32_t count, uint32_t flags);
extern int32_t NPCGetGeneratorSinglePointPath(int32_t zone);
extern int32_t NPCFindGeneratorPath(int32_t zone, int32_t near);
extern int32_t func_80082BAC(SpawnZone *zone, int32_t npc, int32_t point, int32_t variant);
extern void NPCRemoveDead(int32_t count, uint32_t flags);
extern int rand(void);

int32_t NPCGenerate(int32_t id)
{
    int32_t result = -1;
    SpawnZone *zone = &generatorInfo[id];
    int32_t count = NPCNumActive;
    int32_t force = gExeTick < 100;
    uint32_t flags = zone->flags;
    int32_t npc;
    int32_t near;
    int32_t point;
    int32_t variant;
    SVec3 *p;
    Vec3 pos;
    int32_t dist;
    int32_t slot;

    force |= (flags >> 14) & 1;

    if (count < *(int16_t *)(gLevData + 0x52) && count < (int32_t)((flags >> 11) & 7)) {
        npc = NPCFindGobjIDForGenerator(count, flags);
        if (npc >= 0) {
            near = NPCGetGeneratorSinglePointPath(id);
            if (near >= 0) {
                pos.vx = zone->points[near]->x;
                pos.vy = zone->points[near]->y;
                pos.vz = zone->points[near]->z;
                EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &pcPos, &dist);
                if (dist < 0x8C0)
                    force = 1;
                if (!force)
                    goto end;
            }
            point = NPCFindGeneratorPath(id, near);
            if (point >= 0) {
                p = zone->points[point];
                D_801369F8.vx = p->x;
                D_801369F8.vy = p->y;
                D_801369F8.vz = p->z;
                EGSGeometry_GetFuzzyDistancePoint2Point(&D_801369F8, &pcPos, &dist);
                EGSDisplayTransformWorldPointToScreen(&D_801369F8, **(int32_t **)(*(uint8_t **)(gPlayerInfo + 0x20) + 0xF8), &D_80136A08);
                if (force || dist >= 0x641 || near >= 0 || D_80136A08.vz <= 0 || (uint32_t)(D_80136A08.vx + 200) >= 0x311) {
                    variant = rand() % (zone->b5 & 3);
                    if (func_80082BAC(zone, npc, point, variant)) {
                        slot = npc - generatorSlotID;
                        gGobjArray[npc]->ai->dist = dist;
                        generatedID = npc;
                        generatedIDTick = gExeTick;
                        genData[slot].zone = id;
                        genData[slot].point = point;
                        genData[slot].variant = variant;
                        NPCNumActive++;
                        result = npc;
                    }
                }
            }
        }
    } else {
        NPCRemoveDead(count, flags);
    }
end:
    return result;
}






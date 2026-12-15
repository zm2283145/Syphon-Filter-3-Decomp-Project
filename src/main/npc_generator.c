/* SF3 unit: npc_generator_deactivate_npcs_immediate | NPCGeneratorDeactivateNPCsImmediate */
/* NPCGeneratorDeactivateNPCsImmediate: names from the SF2 prototype SYPHON.MAP (0x8007C5F8). */
#include <stdint.h>

extern short generatedID;
extern uint8_t **gGobjArray[]; /* unsized: keeps retail's lui addressing beside the GP-relative generatedID */
extern int npcGetActive(int start, int kind);
extern int NPCGetGeneratorIndex(int npc);
extern void NPCDeactivateImmediate(int npc);
extern void NPCAbortGenerator(uint8_t *gobj);

void NPCGeneratorDeactivateNPCsImmediate(int generator)
{
    int npc;

    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(npc) == generator) {
            NPCDeactivateImmediate(npc);
        }
    }
    if (generatedID >= 0 && NPCGetGeneratorIndex(generatedID) == generator) {
        NPCAbortGenerator(gGobjArray[0][generatedID]);
    }
}




/* SF3 unit: npc_generator_max_active | NPCSetGeneratorMaxActive */
#include "sf3/recovered.h"

extern uint8_t *sf3_npc_generator_table;

void NPCSetGeneratorMaxActive(uint32_t index, uint32_t maximum)
{
    uint32_t mask = 0xffffc7ff;
    uint32_t base = (uint32_t)sf3_npc_generator_table;
    index = (index << 4) + base;
    *(uint32_t *)index = (*(uint32_t *)index & mask) | ((maximum & 7) << 11);
}

/* SF3 unit: npc_find_gobj_id_for_generator | NPCFindGobjIDForGenerator */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Cycles through the five generator
 * slots and returns the id of the first gobj whose state is not busy. */
extern short npcGenSlotInc;
extern short generatorSlotID;

short NPCFindGobjIDForGenerator(void)
{
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray+0");
    int i;
    for (i = 0; i < 5; i++) {
        uint8_t *gobj;
        if (++npcGenSlotInc >= 5)
            npcGenSlotInc = 0;
        gobj = gGobjArrayFar[0][generatorSlotID + npcGenSlotInc];
        if (!(**(int **)(gobj + 28) & 0x80))
            return *(short *)(gobj + 2);
    }
    return -1;
}
/* SF3 unit: npc_get_generator_single_point_path | NPCGetGeneratorSinglePointPath */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Generator records are 16 bytes:
 * +4 path point count, +8 point pointer list; points carry three signed
 * direction bytes at +8..+10 (authored view). Returns the first point that
 * leads nowhere, or -1. */
int NPCGetGeneratorSinglePointPath(int generator)
{
    extern uint8_t *generatorInfoFar[] __asm__("generatorInfo+0");
    int result = -1;
    uint8_t *info = generatorInfoFar[0] + generator * 16;
    int count = info[4];
    int i;
    for (i = 0; i < count; i++) {
        int8_t *point = (*(int8_t ***)(info + 8))[i];
        if (point[8] <= 0 && point[9] <= 0 && point[10] <= 0) {
            result = i;
            break;
        }
    }
    return result;
}
/* SF3 unit: npc_find_generator_path | NPCFindGeneratorPath */
#include "sf3/recovered.h"

int32_t NPCFindGeneratorPath(int32_t generator, int32_t exclude)
{
    extern uint8_t *generatorInfoFar[] __asm__("generatorInfo");
    extern int16_t generatorSlotID;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    uint8_t *info = generatorInfoFar[0] + generator * 16;
    int32_t count = info[4];
    int32_t start = rand() % count;
    int32_t i, j, path, data;

    for (i = 0; i < count; i++) {
        path = i + start;
        if (path >= count)
            path -= count;
        if (path == exclude)
            continue;
        data = (*(int32_t **)(info + 8))[path];
        for (j = 0; j < 5; j++) {
            int32_t id = generatorSlotID + j;
            if (*(int16_t *)(*(uint8_t **)((uint8_t *)gGobjArrayFar[0][id] + 24) + 8) > 0
                && *(int32_t *)(gameObjectsInfoFar[0] + id * 76 + 44) == data)
                path = -1;
        }
        if (path >= 0)
            return path;
    }
    return -1;
}

/* SF3 unit: npc_create_generator | NPCCreateGenerator */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

typedef struct {
    uint8_t pad0[2];
    uint16_t flags;
    uint8_t pad4;
    uint8_t healthClass;
    uint8_t pad6[2];
    const uint32_t *parameters;
    const uint8_t *models;
} Generator;

typedef struct {
    uint32_t model;
    uint8_t pad4[32];
    uint32_t flags;
    uint16_t status;
    uint8_t group;
    uint8_t pad43;
    uint32_t parameter;
    uint8_t pad48[28];
} ObjectInfo;

typedef struct {
    uint16_t group;
    uint8_t pad2[6];
    void *model;
    uint8_t pad12[8];
} ModelInfo;

int NPCCreateGenerator(const Generator *input, int id, int parameterIndex, int modelIndex)
{
    extern uint8_t **generatorObjects __asm__("gGobjArray");
    extern ObjectInfo *generatorInfos __asm__("gameObjectsInfo");
    extern ModelInfo *generatorModels __asm__("gameObjectsModelInfo");
    extern ModelInfo *volatile generatorModelsReload;
    extern ObjectInfo *volatile generatorInfosReload;
    extern void EGSAnimHMDLinkModel(void *, void *);
    extern void NPCGobjInit(uint8_t *);
    register const Generator *generator __asm__("$19") = input;
    register uint32_t offset __asm__("$17");
    register uint8_t *object __asm__("$18");
    register uint8_t **objects __asm__("$8");
    register int modelOffset __asm__("$16");
    register const uint32_t *parameters __asm__("$2");
    register const uint8_t *models __asm__("$3");
    register ObjectInfo *info __asm__("$4");
    register uint32_t parameter __asm__("$5");
    register int model __asm__("$3");
    register uint32_t group __asm__("$3");
    register uint8_t *argObject __asm__("$4");
    register const uint32_t *parameterAddress __asm__("$6");
    register uint32_t parameterOffset __asm__("$6");
    register uint32_t health __asm__("$2");
    register int16_t *vitals __asm__("$3");

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND(generator);
    offset = id * 4;
    BIND(offset);
    objects = generatorObjects;
    BIND(objects);
    parameterOffset = parameterIndex * 4;
    __asm__ ("" : "=r"(parameterOffset) : "0"(parameterOffset) : "memory");
    parameters = generator->parameters;
    models = generator->models;
    info = generatorInfos;
    __asm__ ("" : "=r"(parameters), "=r"(models), "=r"(info)
               : "0"(parameters), "1"(models), "2"(info));
    objects = (uint8_t **)((uint32_t)offset + (uint32_t)objects);
    parameterAddress = (uint32_t *)(parameterOffset + (uint32_t)parameters);
    models += modelIndex;
    __asm__ ("" : "=r"(objects), "=r"(parameterAddress), "=r"(models)
               : "0"(objects), "1"(parameterAddress), "2"(models));
    offset = ((offset + id) * 4 - id) * 4;
    BIND(offset);
    info = (ObjectInfo *)((uint32_t)offset + (uint32_t)info);
    object = *objects;
    parameter = *parameterAddress;
    model = *models;
    __asm__ ("" : "=r"(object), "=r"(parameter), "=r"(model)
               : "0"(object), "1"(parameter), "2"(model), "r"(info));

    {
        register uint32_t marker __asm__("$2") = 99;
        __asm__ ("" : "=r"(marker) : "0"(marker), "r"(model));
        info->status = marker;
        __asm__ ("" : "=r"(model) : "0"(model) : "memory");
    }
    modelOffset = (model << 2) + model;
    BIND(modelOffset);
    info->model = model;
    info->parameter = parameter;
    {
        register uint32_t flags __asm__("$2");
        __asm__ ("" : : : "memory");
        flags = generator->flags;
        __asm__ ("" : "=r"(flags) : "0"(flags) : "memory");
        modelOffset <<= 2;
        BIND(modelOffset);
        info->flags = flags & 0x7fff;
    }
    EGSAnimHMDLinkModel(*(void **)(object + 8),
                        ((ModelInfo *)((uint32_t)modelOffset + (uint32_t)generatorModels))->model);
    {
        register ModelInfo *base __asm__("$2") = generatorModelsReload;
        register ObjectInfo *newInfos __asm__("$2");
        __asm__ ("" : "=r"(object) : "0"(object), "r"(base));
        argObject = object;
        BIND(argObject);
        modelOffset += (uint32_t)base;
        BIND(modelOffset);
        newInfos = generatorInfosReload;
        group = ((ModelInfo *)modelOffset)->group;
        __asm__ ("" : "=r"(group) : "0"(group), "r"(newInfos));
        offset += (uint32_t)newInfos;
        BIND(offset);
        ((ObjectInfo *)offset)->group = group;
    }
    object[39] = 0;
    __asm__ ("" : : : "memory");
    health = generator->healthClass;
    vitals = *(int16_t **)(object + 24);
    __asm__ ("" : "=r"(health), "=r"(vitals) : "0"(health), "1"(vitals));
    health = ((health >> 2) << 5) + 100;
    vitals[3] = health;
    vitals[4] = health;
    NPCGobjInit(argObject);
    **(uint32_t **)(object + 28) |= 4;
    object[39] &= ~2u;
    GSActivateGameObject(object);
    return 1;
#undef BIND
}

/* SF3 unit: npc_generate | NPCGenerate */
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






/* SF3 unit: npc_abort_generator | NPCAbortGenerator */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Built with cc1 -G16: gameObjectsInfo
 * is declared as a 12-byte view so it keeps retail's lui addressing while
 * the module variables stay GP-relative. */
extern short generatedID;
extern unsigned char NPCNumActive;
extern uint8_t *gameObjectsInfo[3]; /* 12-byte view: cc1 -G16 keeps lui addressing */
extern void GSDeactivateGameObject(uint8_t *gobj);

void NPCAbortGenerator(uint8_t *gobj)
{
    if (generatedID == *(short *)(gobj + 2)) {
        gobj[39] |= 2;
        NPCNumActive--;
        GSDeactivateGameObject(gobj);
        *(int *)(gameObjectsInfo[0] + generatedID * 76 + 44) = 0;
        {
            uint8_t *brain = *(uint8_t **)(gobj + 24);
            generatedID = -1;
            *(short *)(brain + 8) = -1;
        }
    }
}
/* SF3 unit: npc_check_generators | NPCCheckGenerators */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800830B4 (792 bytes). NPCCheckGenerators: SF2 prototype SYPHON.MAP name (0x8007CE6C, opcode-shape ratio 1.000 with
 * the prototype body; unique best). Own SF3 reconstruction following the SF1 decomp's NPCCheckGenerators (zm2283145
 * SF1 project, src/recovered/counterpart_matches.c, SF1 0x8005F834). SF3 differences: first aborts the last generated
 * NPC (NPCAbortGenerator on gGobjArray[generatedID]) once 5 ticks have passed, and returns 0 while generatedID,
 * NPCPopRemoveID or NPCPopAddID is pending; sectors are 64 bytes and the player sector comes from the player camera
 * gobj (+0x1A0); a generator fires when its word has bit 0x8000 and a non-zero count and NPCGenerate returns >= 0 (no
 * count bookkeeping here). Walks the player sector and its neighbours, alternating direction after each spawn. */
int32_t NPCCheckGenerators(void)
{
    typedef struct SfGenLevel { uint8_t pad_00[144]; uint8_t adj[1][16]; } SfGenLevel;
    typedef struct SfGenActivation { int32_t count; uint8_t *gens; } SfGenActivation;
    extern uint32_t sfGenExeTick[] __asm__("gExeTick");
    extern int32_t sfGenSectorCount[] __asm__("gTerrSectorCount");
    extern uint8_t *sfGenTerrSector[] __asm__("gTerrSector");
    extern uint8_t *sfGenLevData[] __asm__("gLevData");
    extern SfGenActivation *sfGenActivation[] __asm__("generatorActivationList");
    extern uint8_t *sfGenInfo[] __asm__("generatorInfo");
    extern uint8_t **sfGenGobjs[] __asm__("gGobjArray");
    extern uint8_t **sfGenPlayerCamera[] __asm__("gPlayerCameraF8");
#define SF_GEN_GABE (*(int16_t *)(sfGenPlayerCamera[0][0] + 0x1A0))
#define SF_GEN_GET_SECTOR(id) ((id) < sfGenSectorCount[0] && (id) >= 0 ? sfGenTerrSector[0] + (id) * 64 : 0)
    extern int16_t generatedID;
    extern uint32_t generatedIDTick;
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint8_t direction;
    extern int32_t NPCGenerate(int32_t generator);
    extern void NPCAbortGenerator(uint8_t *gobj);
    int32_t tried;
    int32_t n;
    uint8_t *adj;
    int32_t i;
    int32_t end;
    int32_t step;
    uint8_t *sector;
    uint8_t *terr;
    int32_t cnt;
    int32_t sectorId;
    SfGenActivation *act;
    int32_t j;
    int32_t g;
    int32_t bit;
    uint32_t w;
    uint8_t *gen;

    if (generatedID >= 0 && sfGenExeTick[0] - generatedIDTick >= 5) {
        NPCAbortGenerator(sfGenGobjs[0][generatedID]);
    }
    if (generatedID >= 0) {
        return 0;
    }
    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        return 0;
    }
    tried = 0;
    i = 0;
    cnt = sfGenSectorCount[0];
    terr = sfGenTerrSector[0];
    adj = ((SfGenLevel *)sfGenLevData[0])->adj[SF_GEN_GABE];
    for (;;) {
        int32_t id = adj[i];
        if (id >= cnt || id < 0 || (uintptr_t)(terr + id * 64) == 0)
            break;
        i++;
    }
    if (!(direction & 1)) {
        n = -1;
        end = i;
        step = 1;
    } else {
        n = i - 1;
        end = -2;
        step = -1;
    }
    for (i = n; i != end; i += step) {
        if (i == -1) {
            sector = SF_GEN_GET_SECTOR(SF_GEN_GABE);
            sectorId = SF_GEN_GABE;
        } else {
            int32_t s = adj[i];
            sector = SF_GEN_GET_SECTOR(s);
            sectorId = adj[i];
        }
        if (sector == 0)
            break;
        act = &sfGenActivation[0][sectorId];
        for (j = 0; j < act->count; j++) {
            if (!(direction & 1))
                g = act->gens[j];
            else
                g = act->gens[act->count - j - 1];
            bit = 1 << (g & 0x1F);
            if (!(tried & bit)) {
                gen = sfGenInfo[0] + g * 16;
                w = *(uint32_t *)gen;
                tried |= bit;
                if ((w & 0x8000) && (w & 0x7FF) && NPCGenerate(g) >= 0) {
                    direction++;
                    return 1;
                }
            }
        }
    }
    return 0;
#undef SF_GEN_GABE
#undef SF_GEN_GET_SECTOR
}

/* SF3 unit: npc_deactivate_generated | NPCDeactivateGenerated */
/* NPCDeactivateGenerated: name from the SF2 prototype SYPHON.MAP; SF3 adds a gSysInfo / object-flag (0x400000) gate. */
#include <stdint.h>
extern int16_t gSysInfo[];
extern void GSDeactivateGameObject(const uint8_t *gobj);

int NPCDeactivateGenerated(uint8_t *gobj)
{
    int deactivated = 0;
    if (**(int32_t **)(gobj + 8)) {
        if (gSysInfo[0] != 0 || !(*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) & 0x400000)) {
            GSDeactivateGameObject(gobj);
            deactivated = 1;
        }
    }
    return deactivated;
}


/* SF3 unit: npc_generator_init | NPCInitHotBoxGenerator NPCInitTerrainGenerator npcInitGenerator */
#include "sf3/recovered.h"

/* Generator records are 16 bytes; only the leading flag word is viewed.
 * Bits 0-10 hold the generator count/limit, bit 14 marks it enabled and
 * bit 15 selects a terrain (vs. hot-box) generator. */
typedef struct SfNpcGenerator16 {
    uint32_t flags;
    uint32_t unknown_04[3];
} SfNpcGenerator16;

extern SfNpcGenerator16 *generatorInfo;

void npcInitGenerator(int32_t index)
{
    SfNpcGenerator16 *generator = &generatorInfo[index];
    generator->flags = ((generator->flags & ~0x3800u) | 0x2800u) & ~0x4000u;
}

void NPCInitTerrainGenerator(int32_t index)
{
    npcInitGenerator(index);
    generatorInfo[index].flags |= 0x8000u;
}

void NPCInitHotBoxGenerator(int32_t index)
{
    npcInitGenerator(index);
    generatorInfo[index].flags &= ~0x8000u;
}

/* SF3 unit: npc_disable_generator | NPCDisableGenerator */
#include "sf3/recovered.h"

/* The table role and record stride are observed; its original name is unknown. */
extern uint8_t *sf3_npc_generator_table;

void NPCDisableGenerator(uint32_t index)
{
    uint32_t mask = 0xffff7fff;
    uint32_t base = (uint32_t)sf3_npc_generator_table;
    index = (index << 4) + base;
    *(uint32_t *)index &= mask;
}

/* SF3 unit: npc_enable_generator | NPCEnableGenerator */
#include "sf3/recovered.h"

/* Generator records are 16 bytes; only the leading flag word is viewed.
 * Bits 0-10 hold the generator count/limit, bit 14 marks it enabled and
 * bit 15 selects a terrain (vs. hot-box) generator. */
typedef struct SfNpcGenerator16 {
    uint32_t flags;
    uint32_t unknown_04[3];
} SfNpcGenerator16;

extern SfNpcGenerator16 *generatorInfo;

void NPCEnableGenerator(int32_t index)
{
    SfNpcGenerator16 *generator = &generatorInfo[index];
    if (generator->flags & 0x7ffu)
        generator->flags |= 0x8000u;
}
/* SF3 unit: npc_try_to_deactivate | NPCTryToDeactivate */
/* SF3 MAIN 0x8008355C: ported from SF2 src/recovered/sf2_sweep_round11.c (NPCTryToDeactivate) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the path-node field as negative / non-negative (SF2: == -1 / != -1).
 * Renamed SF2-address labels: D_8011F898->D_801225E8, sf_func_800777FC->NPCIsSpecial. */
#include "sf2/recovered.h"

/* NPCTryToDeactivate: Picks the lowest-priority active NPC that is out of view (or any when forced) and deactivates it, rate-limited by tick. */
void NPCTryToDeactivate(int32_t force, int32_t id)
{
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerCameraF8_l[] __asm__("gPlayerCameraF8");
    extern uint32_t deactivatedIDTick;
    extern int16_t generatedID;
    extern uint32_t D_801225E8;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    extern uint8_t NPCIsSpecial(int32_t id);
    extern uint8_t EGSDisplayHMDInActiveSector(uint8_t *camera, uint8_t *frame);
    extern void NPCDeactivateImmediate(int32_t id);
    uint32_t tick = gExeTick_l[0];
    int32_t player = **(int16_t **)(gPlayerInfo_l[0] + 20);
    int32_t best = 0;
    uint8_t *bestG;
    int32_t n;
    uint8_t *g;

    bestG = 0;
    if (tick - deactivatedIDTick < 6)
        return;
    if (generatedID >= 0 && tick - D_801225E8 < 21)
        return;
    for (n = npcGetActive(0, 5); n >= 0; n = npcGetActive(-1, 5)) {
        uint32_t *info;
        int32_t score;

        g = ((uint8_t **)gGobjArray_l[0])[n];
        info = *(uint32_t **)(g + 28);
        if (g[39] & 1)
            continue;
        if (NPCIsSpecial(n) && !(*info & 4))
            continue;
        if (!force && !(*info & 4)
            && (*(int16_t *)(*(uint8_t **)(g + 24) + 8) >= 0 || g[38] == 17
                || (*(uint8_t **)(g + 8))[8] & 0x40)
            && EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8)))
            continue;
        if (n == player)
            continue;
        score = (int16_t)((int16_t *)info)[7];
        if (*info & 4)
            score += 100;
        if (!EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8))) {
            score += 1000000;
        } else {
            if (g[38] != 17 && !((*(uint8_t **)(g + 8))[8] & 0x40))
                score += 100000;
            if (*(int16_t *)(*(uint8_t **)(g + 24) + 8) < 0)
                score += 10000;
            if (!(*info & 0x40))
                score += 1000;
        }
        if (best < score) {
            best = score;
            bestG = g;
        }
    }
    if (bestG) {
        uint16_t rid = *(uint16_t *)(bestG + 2);

        NPCPopAddID = id;
        NPCPopRemoveID = rid;
        deactivatedIDTick = gExeTick_l[0];
        NPCDeactivateImmediate((int16_t)rid);
    } else {
        uint8_t *self = ((uint8_t **)gGobjArray_l[0])[id];

        if (!(self[39] & 1) && !NPCIsSpecial(id))
            self[39] |= 2;
    }
}

/* SF3 unit: npc_remove_dead | NPCRemoveDead */
#include "sf3/recovered.h"

void NPCRemoveDead(void)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern int npcGetActive(int, int);
    extern void NPCDeactivateGenerated(uint8_t *npc);
    int32_t oldest = 0;
    uint8_t *victim = 0;
    int32_t id;

    for (id = npcGetActive(0, 5); id >= 0; id = npcGetActive(-1, 5)) {
        uint8_t *npc = (uint8_t *)gGobjArray[id];
        uint8_t *ai;
        int32_t age;
        if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) >= 0)
            continue;
        if (npc[38] == 17)
            continue;
        if ((*(uint8_t **)(npc + 8))[8] & 0x40)
            continue;
        if (id == **(int16_t **)(gPlayerInfo[0].gobj + 20))
            continue;
        ai = *(uint8_t **)(npc + 28);
        age = *(int16_t *)(ai + 14);
        if (*(uint32_t *)ai & 4)
            age += 100;
        if (oldest < age) {
            oldest = age;
            victim = npc;
        }
    }
    if (victim) {
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(victim + 28) + 8) + 36) &= 0xffe0ffff;
        if (**(uint32_t **)(victim + 28) & 4)
            NPCDeactivateGenerated(victim);
        else
            victim[39] |= 2;
    }
}

/* SF3 unit: npc_activation_ok | NPCActivationOK */
#include "sf3/recovered.h"

int NPCActivationOK(int id)
{
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint32_t deactivatedIDTick;
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t NPCNumActive;
    extern uint8_t NPCEndActivationFlag;
    extern int16_t generatedID;
    extern uint8_t *gLevData_l[] __asm__("gLevData");
    extern void LevelGetPathInfo_l(int id, int32_t *a, int32_t *path) __asm__("LevelGetPathInfo");
    extern void NPCTryToDeactivate_l(int a, int id) __asm__("NPCTryToDeactivate");
    int ok = 1;
    uint8_t *g;
    uint8_t numActive;
    int32_t info;
    int32_t path;

    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        if (NPCPopAddID != id && gExeTick_l[0] - deactivatedIDTick < 5) {
            return 0;
        }
        NPCPopAddID = -1;
    }
    g = (*(uint8_t ***)gGobjArray_l)[id];
    if (**(uint32_t **)(g + 28) & 8) {
        return 1;
    }
    if (**(uint32_t **)(g + 28) & 0x80) {
        return 0;
    }
    numActive = NPCNumActive;
    LevelGetPathInfo_l(id, &info, &path);
    if (path != 0) {
        if (NPCEndActivationFlag) {
            return 0;
        }
        if (generatedID == id) {
            generatedID = -1;
        } else {
            int16_t n = *(int16_t *)(*(uint8_t **)(g + 24) + 8);
            if (!(n > 0)) {
            deny:
                g[39] |= 2;
                return 0;
            }
            if (numActive >= *(int16_t *)((*(uint8_t **)gLevData_l) + 82)) {
                if (NPCPopRemoveID < 0) {
                    NPCTryToDeactivate_l(0, id);
                }
                ok = 0;
            }
        }
    } else {
        goto deny;
    }
    if (ok && !(**(uint32_t **)(g + 28) & 4)) {
        NPCNumActive++;
    }
    return ok;
}

/* SF3 unit: npc_incapacitate | NPCIncapacitate */
#include "sf3/recovered.h"

/* NPCIncapacitate: SYPHON.MAP name. Knocks the NPC out: clears its active bit, plays action 45, clears its AI state bits
 * 16-20, resets its target and LOS sighting, and removes its collision box if it has one (+28 state bit 0x8000). */
void NPCIncapacitate(int32_t id)
{
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    extern void NPCSetLOSFirstSeen_l(uint8_t *gobj, int32_t seen) __asm__("NPCSetLOSFirstSeen");
    extern void CobjRemoveCollisionBoxGobj_l(uint8_t *gobj) __asm__("CobjRemoveCollisionBoxGobj");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    gobj[39] &= ~1;
    CASRequestAction_l(*(int16_t *)(gobj + 2), 45);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xFFE0FFFF;
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 46) = -1;
    **(int16_t **)(gobj + 20) = -1;
    NPCSetLOSFirstSeen_l(gobj, 0);
    if (**(uint32_t **)(gobj + 28) & 0x8000) {
        CobjRemoveCollisionBoxGobj_l(gobj);
        **(uint32_t **)(gobj + 28) &= ~0x8000;
    }
}

/* SF3 retail BIN/INIT.OVL +0x524..+0xB34: LevelLoadWorldBin (868 bytes) and iLevelLoadDatFileInit (684 bytes), linked as one 1,552-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* LevelLoadWorldBin (SF2 SYPHON.MAP order name): loads or locates the level world .BIN and relocates its model, object, generator and sector-activation tables. */
struct WorldBin {
    int32_t f00;
    int32_t numSectors;
    int32_t objCount;
    int32_t uniqueObjCount;
    int32_t generatorCount;
    int32_t f14;
    int32_t f18;
    int32_t modelInfo;
    int32_t objInfo;
    int32_t objActivation;
    int32_t generators;
    int32_t generatorActivation;
    int32_t data30;
};
struct LoadHeader { uint8_t pad00[12]; int32_t worldOffset; uint8_t pad10[32]; int32_t base; };
struct ModelReloc { int32_t f00; int32_t name; int32_t f08; int32_t word0c; int32_t f10; };
struct ObjInfo { uint8_t pad00[44]; int32_t path; uint8_t pad30[28]; };
struct Generator { int32_t f00; uint8_t count; uint8_t pad05[3]; int32_t *list; int32_t word0c; };
struct Activation { int32_t count; int32_t *ids; };

void LevelLoadWorldBin(uint8_t preloaded)
{
    extern struct LoadHeader *levelLoadHeader_801222E8;
    extern struct WorldBin *gWorldBin_801222F4;
    extern int16_t gSysInfo[];
    extern char *gLevelNames[];
    extern char D_8015EB1C[];
    extern int32_t gNumSectors;
    extern int32_t gLevelGameObjCount;
    extern int32_t gLevelUniqueGameObjCount_801222B0;
    extern int32_t gNPCGeneratorCount;
    extern int32_t D_80121F78;
    extern int32_t D_801222B8;
    extern int32_t *D_80121F80;
    extern struct ModelReloc *gModelInfo __asm__("gameObjectsModelInfo");
    extern struct ObjInfo *gObjInfo __asm__("gameObjectsInfo");
    extern struct Activation *objActivationList;
    extern struct Generator *generatorInfo;
    extern struct Activation *generatorActivationList_801222DC;
    extern int32_t SysLoadData();
    extern void NPCInitTerrainGenerator();
    char path[32];
    int32_t base;
    int32_t i;
    int32_t j;
    int32_t k;
    struct ModelReloc *mi;
    struct ObjInfo *info;
    struct Generator *gen;
    struct Activation *obj;
    struct Activation *genAct;
    char *name;

    if (preloaded) {
        gWorldBin_801222F4 = (struct WorldBin *)(levelLoadHeader_801222E8->base + levelLoadHeader_801222E8->worldOffset);
        base = (int32_t)gWorldBin_801222F4;
    } else {
        name = gLevelNames[gSysInfo[0]];
        sprintf(path, D_8015EB1C, name, name);
        SysLoadData(path, &gWorldBin_801222F4, 0);
        base = (int32_t)gWorldBin_801222F4;
    }
    gNumSectors = gWorldBin_801222F4->numSectors;
    gLevelGameObjCount = gWorldBin_801222F4->objCount;
    gLevelUniqueGameObjCount_801222B0 = gWorldBin_801222F4->uniqueObjCount;
    gNPCGeneratorCount = gWorldBin_801222F4->generatorCount;
    D_80121F78 = gWorldBin_801222F4->f14;
    D_801222B8 = gWorldBin_801222F4->f18;
    gModelInfo = (struct ModelReloc *)(base + gWorldBin_801222F4->modelInfo);
    gObjInfo = (struct ObjInfo *)(base + gWorldBin_801222F4->objInfo);
    objActivationList = (struct Activation *)(base + gWorldBin_801222F4->objActivation);
    if (gNPCGeneratorCount > 0)
        generatorInfo = (struct Generator *)(base + gWorldBin_801222F4->generators);
    else
        generatorInfo = 0;
    D_80121F80 = &gWorldBin_801222F4->data30;
    generatorActivationList_801222DC = (struct Activation *)(base + gWorldBin_801222F4->generatorActivation);
    for (i = 0; i < gLevelUniqueGameObjCount_801222B0; i++) {
        mi = &gModelInfo[i];
        mi->name = base + mi->name;
        mi->word0c = base + mi->word0c;
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        info = &gObjInfo[i];
        if (info->path != 0)
            info->path = base + info->path;
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        gen = &generatorInfo[i];
        NPCInitTerrainGenerator(i);
        gen->list = (int32_t *)(base + (int32_t)gen->list);
        gen->word0c = base + gen->word0c;
        for (j = 0; j < gen->count; j++)
            gen->list[j] = base + gen->list[j];
    }
    for (i = 0; i < gNumSectors; i++) {
        obj = &objActivationList[i];
        genAct = &generatorActivationList_801222DC[i];
        obj->ids = (int32_t *)(base + (int32_t)obj->ids);
        genAct->ids = (int32_t *)(base + (int32_t)genAct->ids);
        for (k = 0; k < obj->count; k++)
            obj->ids[k] = (int32_t)&gObjInfo[obj->ids[k]];
    }
}

/* iLevelLoadDatFileInit (SF2 SYPHON.MAP order name): resets the level objective, briefing and level sound state before a level .DAT is read. */
struct LevelObjectives {
    int32_t f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    int32_t a28[11];
    int16_t b54[11];
    int16_t c6a[11];
    uint8_t d80[11];
    uint8_t e8b[11];
    uint8_t f96[11];
    uint8_t pad_a1[47];
    int16_t subA[6];
    int16_t subB[6];
    uint8_t subC[6];
    uint8_t pad_ee[26];
    int32_t g88[2];
    int32_t h90[2];
    int32_t i98[2];
    int16_t ja0[2][11];
    uint8_t ke4[2];
    uint8_t le6[2];
};
struct LevelEntry92 { int32_t f00; uint8_t pad[88]; };
struct LevelBriefing { uint8_t pad[12]; int32_t f0c; uint8_t pad2[8]; };
struct AmbientSounds { int32_t f00; int16_t a[8]; int16_t b[8]; uint8_t c[8]; uint8_t d[8]; };

void iLevelLoadDatFileInit(void)
{
    extern int32_t D_801222D0;
    extern int32_t mNextTickAllowMsgIncompleteObjectives;
    extern int32_t sf_level_objective_tick_801222BC;
    extern struct LevelEntry92 D_8012B1E4[8];
    extern struct LevelBriefing mLevelBriefings_8012B4C0[2];
    extern struct LevelBriefing *gBriefings;
    extern struct LevelObjectives mLevelObjectives;
    extern struct LevelObjectives *gObjectives;
    extern uint8_t D_8012E32C[30];
    extern int32_t mLevelInitSounds;
    extern int32_t gLevelSOLMSounds;
    extern int32_t gLevelEOLMSounds;
    extern struct AmbientSounds gLevelAmbientObjectSounds;
    extern int32_t InitGlobal_8016EE04;
    extern uint8_t *D_801223D8;
    extern int32_t gStallLoadedWord __asm__("gStallLoaded");
    extern void PickupInitData();
    extern void ObjectInitData();
    extern void NPCInitData();
    int32_t i;
    int32_t j;

    gExeTick = 0;
    D_801222D0 = 0;
    mNextTickAllowMsgIncompleteObjectives = 0;
    sf_level_objective_tick_801222BC = 0;
    PickupInitData();
    ObjectInitData();
    NPCInitData();
    for (i = 0; i < 8; i++)
        D_8012B1E4[i].f00 = 0;
    gBriefings = mLevelBriefings_8012B4C0;
    for (i = 0; i < 2; i++)
        mLevelBriefings_8012B4C0[i].f0c = 0;
    gObjectives = &mLevelObjectives;
    for (i = 0; i < 11; i++) {
        mLevelObjectives.a28[i] = -1;
        mLevelObjectives.b54[i] = -1;
        mLevelObjectives.c6a[i] = -1;
        mLevelObjectives.d80[i] = 0;
        mLevelObjectives.e8b[i] = 0;
        mLevelObjectives.f96[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mLevelObjectives.h90[i] = 0;
        mLevelObjectives.i98[i] = 0;
        for (j = 0; j < 11; j++)
            mLevelObjectives.ja0[i][j] = -1;
        mLevelObjectives.g88[i] = -1;
        mLevelObjectives.ke4[i] = 0;
        mLevelObjectives.le6[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        mLevelObjectives.subA[i] = -1;
        mLevelObjectives.subB[i] = -1;
        mLevelObjectives.subC[i] = 0;
    }
    mLevelObjectives.f00 = 0;
    mLevelObjectives.f24 = 0;
    mLevelObjectives.f18 = 0;
    mLevelObjectives.f04 = 0;
    mLevelObjectives.f08 = 0;
    mLevelObjectives.f0c = 0;
    mLevelObjectives.f10 = 0;
    mLevelObjectives.f14 = -1;
    mLevelObjectives.f1c = 0;
    mLevelObjectives.f20 = 0;
    for (i = 0; i < 30; i++)
        D_8012E32C[i] = 19;
    mLevelInitSounds = 0;
    gLevelSOLMSounds = 0;
    gLevelEOLMSounds = 0;
    gLevelAmbientObjectSounds.f00 = 0;
    for (i = 0; i < 8; i++) {
        gLevelAmbientObjectSounds.a[i] = -1;
        gLevelAmbientObjectSounds.b[i] = -1;
        gLevelAmbientObjectSounds.c[i] = 0;
        gLevelAmbientObjectSounds.d[i] = 0;
    }
    InitGlobal_8016EE04 = 0;
    gStallLoadedWord = 0;
    *D_801223D8 = 0;
}

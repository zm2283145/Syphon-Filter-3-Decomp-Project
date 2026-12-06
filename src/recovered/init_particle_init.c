/* SF3 retail BIN/INIT.OVL +0xC13C..+0xC430: ParticleInit (756 bytes); the assembler pads its .text to 768 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* ParticleInit (SF2 twin): particle groups, pools, point-source lights and the cosine table. Renamed labels: D_8011F7C0->D_80122510, D_8011F7D0->D_80122520, D_8011F7D4->D_80122524, D_8011F7E0->D_80122530, D_8011F7E4->D_80122534, D_8011F800->D_80122550, D_8011F804->D_80122554, D_8011F828->D_80122578, D_8011F82C->D_8012257C, D_8011F83C->D_8012258C, D_8012FCBC->D_801332E0, D_80133300->D_80136924, D_80133304->D_80136928, D_80133350->D_80136974, sf_particle_find_floor_override_8011f7c8->sf_particle_find_floor_override_80122518. */
/* ParticleInit: Particle system init: 40 particle groups (pool and update list), the second-camera particle buffer in multiplayer, resets the group pool, the 120 particles and all particle state words, creates the two point-source lights with their frames, posts the particle-ready message, fills the 32-entry cosine table and runs ParticleUpdateGlass. */
void ParticleInit(void)
{
    struct PGroup { int32_t f0; uint8_t pad04[0x1c]; int16_t f20; uint8_t pad22[6]; int16_t f28; uint8_t pad2a[2]; uint8_t f2c; uint8_t f2d; uint8_t f2e; uint8_t f2f; uint8_t f30; uint8_t pad31[11]; };
    struct PPart { uint32_t f0; uint8_t pad04[2]; int16_t f6; uint8_t pad08[0x6c]; };
    struct PLight { uint8_t pad00[0x2c]; SfAddress frame; uint8_t pad30[4]; };
    extern int16_t numGroups;
    extern struct PGroup *particleGroupPool;
    extern uint8_t *groupUpdateList;
    extern SfAddress camera2Particle;
    extern int16_t groupUpdateListIndex;
    extern int16_t D_80122550;
    extern struct PPart D_801332E0[];
    extern struct PLight D_80136974[];
    extern int16_t D_80122510;
    extern int16_t numActiveGroups;
    extern int16_t numActiveParticles;
    extern int16_t D_80122520;
    extern uint32_t sf_particle_find_floor_override_80122518;
    extern int16_t D_8012258C;
    extern int8_t D_80122534;
    extern int32_t fireLightGroup;
    extern int32_t prevFireLightGroup;
    extern int16_t particleTaserState;
    extern int32_t tracerGroup;
    extern int32_t shellGroup;
    extern int32_t D_80122554;
    extern int8_t particleHotboxFlag;
    extern int8_t D_8012257C;
    extern int8_t D_80122578;
    extern int32_t D_80136928;
    extern int32_t D_80136924;
    extern int32_t particleWind;
    extern int8_t externalWindFlag;
    extern int32_t D_80122524;
    extern int8_t D_80122530;
    extern int16_t cosTable[];
    extern int32_t EGSFrameCreate(SfAddress *frame);
    extern void ParticleUpdateGlass(struct PGroup *pool);
    int32_t i;

    numGroups = 40;
    particleGroupPool = (struct PGroup *)EGSMemMalloc(numGroups * sizeof(struct PGroup));
    groupUpdateList = (uint8_t *)EGSMemMalloc(numGroups + 1);
    if (gMultiPlayerFlag != 0)
        camera2Particle = EGSMemMalloc(0x2D00);
    for (i = 0; i < numGroups; i++) {
        struct PGroup *g = &particleGroupPool[i];
        g->f2c = 0xFF;
        g->f2f = 0;
        g->f2d = 0;
        g->f2e = 0;
        g->f30 = i;
        g->f0 = 0;
        g->f28 = -1;
        g->f20 = 0;
        groupUpdateList[i] = 0xFF;
    }
    groupUpdateList[numGroups] = 0xFF;
    groupUpdateListIndex = 0;
    D_80122550 = 0;
    for (i = 0; i < 120; i++) {
        D_801332E0[i].f6 = -0x8000;
        D_801332E0[i].f0 &= 0xF9FFFFFF;
    }
    D_80122510 = 0;
    numActiveGroups = 0;
    numActiveParticles = 0;
    D_80122520 = 0;
    sf_particle_find_floor_override_80122518 = 0x80000001;
    D_8012258C = 0;
    D_80122534 = 0;
    fireLightGroup = 0;
    prevFireLightGroup = 0;
    particleTaserState = 0;
    tracerGroup = 0;
    shellGroup = 0;
    D_80122554 = 0;
    particleHotboxFlag = 0;
    D_8012257C = 0;
    D_80122578 = 0;
    D_80136928 = 0;
    D_80136924 = 0;
    particleWind = 0;
    externalWindFlag = 0;
    D_80122524 = 0;
    D_80122530 = 0;
    for (i = 0; i < 2; i++) {
        EGSDisplayPointSourceInit((uint8_t *)&D_80136974[i]);
        EGSFrameCreate(&D_80136974[i].frame);
        EGSDisplayPointSourceFrame((uint32_t *)&D_80136974[i], D_80136974[i].frame);
        EGSDisplayPointSourceParams((uint8_t *)&D_80136974[i], 100, 0x20FFFFFF);
    }
    SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    for (i = 0; i < 32; i++)
        cosTable[i] = rcos(i << 7);
    ParticleUpdateGlass(particleGroupPool);
}

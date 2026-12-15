/* SF3 unit: particle_group_add | particleGroupAdd */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_group_add.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleGroupAdd(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    groupUpdateList[groupUpdateListIndex] = group[0x30];
    group[0x31] = groupUpdateListIndex;
    groupUpdateListIndex++;
    numActiveGroups++;
}

/* SF3 unit: particle_group_delete | particleGroupDelete */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_group_delete.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleGroupDelete(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    extern unsigned char *particleGroupPool;
    groupUpdateListIndex--;
    numActiveGroups--;
    groupUpdateList[group[0x31]] = groupUpdateList[groupUpdateListIndex];
    particleGroupPool[groupUpdateList[groupUpdateListIndex] * 60 + 0x31] = group[0x31];
    groupUpdateList[groupUpdateListIndex] = 255;
}

/* SF3 unit: particle_delete_poly | particleDeletePoly */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_delete_poly.c; names from the SF2 SYPHON.MAP. */

void particleDeletePoly(uint8_t *p, int sprite)
{
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0"); /* retail reaches gMultiPlayerFlag with lui here */
    extern uint8_t *camera;
    extern uint8_t *camera2;
    extern uint8_t *camera2Particle;
    if (sprite) {
        EGSDisplayDeleteSprite(camera, p + 48);
        if (gMultiPlayerFlagFar[0]) {
            EGSDisplayDeleteSprite(camera2, camera2Particle + p[41] * 96 + 4);
            (camera2Particle + p[41] * 96)[92] = 0;
        }
    } else {
        EGSDisplayDeletePoly((SfAddress)camera, p + 48);
        if ((*(unsigned int *)(p + 60) & 0xff000000) != 0x24000000 && gMultiPlayerFlagFar[0])
            EGSDisplayDeletePoly((SfAddress)camera2, camera2Particle + p[41] * 96 + 4);
    }
}



/* SF3 unit: particle_add_poly | particleAddPoly */
#include "sf3/recovered.h"

void particleAddPoly(uint8_t *particle, int32_t sprite)
{
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void *camera;
    extern void *camera2;
    extern uint8_t *camera2Particle;

    camera = **(void ***)(*(uint8_t **)(*(uint8_t **)gPlayerInfo + 32) + 248);
    if (sprite) {
        EGSDisplayAddSprite(camera, particle + 48);
        if (gMultiPlayerFlagFar[0]) {
            camera2 = **(void ***)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 0x594) + 32) + 248);
            EGSDisplayAddSprite(camera2, camera2Particle + particle[41] * 96 + 4);
            (camera2Particle + particle[41] * 96)[92] = 1;
        }
    } else {
        EGSDisplayAddPoly(camera, particle + 48);
        if ((*(uint32_t *)(particle + 60) & 0xff000000) != 0x24000000 && gMultiPlayerFlagFar[0]) {
            camera2 = **(void ***)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 0x594) + 32) + 248);
            EGSDisplayBuildTile1(camera2Particle + particle[41] * 96 + 4, 0, 400);
            EGSDisplayAddPoly(camera2, camera2Particle + particle[41] * 96 + 4);
        }
    }
}
/* SF3 unit: particle_free | ParticleFree */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8006EFBC (720 bytes). ParticleFree: SF2 prototype SYPHON.MAP name (0x80069B2C, unique best opcode-shape
 * twin, ratio 1.000). Own SF3 reconstruction from the retail code. Unlinks particle p from its group (p is the group's
 * first particle, else prev->next = p->next): deletes its poly (particleDeletePoly(p, 0), or (p, 1) for type-4 groups
 * shown to the second player or in multiplayer; not for mode-6 groups), marks it dead (life -0x8000) and decrements
 * numActiveParticles. When the group empties it is reset (count, light -1, limit 0xFF, flags, type 5, fireLightGroup
 * cleared) and handed to particleGroupDelete; D_80122510 receives (group - particleGroupPool) / sizeof(group) - retail
 * divides the element index by the element size again (an original bug, kept). For a particle with the active bit, the
 * 2-bit camera field of its pool record (D_801332C0[index], 116-byte records) is masked (&= 2 for camera-1-only
 * particles, else &= 1 with the count restored) and a fully released record updates the free-slot hint D_80122550 and
 * parks the next record's life at -0x8000. The group is accessed through a struct (SfParticleGroup), which gives
 * retail's store scheduling. */
typedef struct {
    uint8_t *first;
    uint8_t pad04[4];
    uint32_t flags;
    uint8_t pad0c[0x20 - 0x0C];
    int16_t count;
    uint8_t pad22[6];
    int16_t light;
    uint8_t pad2a[2];
    uint8_t limit;
    uint8_t player2;
    uint8_t bias;
    uint8_t b2f;
    uint8_t pad30[4];
    int32_t mode;
    int32_t type;
} SfParticleGroup;
void ParticleFree(SfParticleGroup *group, uint8_t *p, uint8_t *prev)
{
    typedef struct {
        uint8_t pad00[0x20];
        uint32_t rgb : 24;
        uint32_t active : 1;
        uint32_t cameras : 2;
        uint32_t rest : 5;
        int16_t angle;
        int16_t life;
        uint8_t pad28[116 - 0x28];
    } SfParticle;
    extern uint16_t numActiveParticles;
    extern SfParticleGroup *particleGroupPool;
    extern int16_t D_80122510;
    extern uint8_t *fireLightGroup;
    extern int16_t D_80122550;
    extern SfParticle D_801332C0[];
    extern void particleDeletePoly(uint8_t *p, int32_t both);
    extern void particleGroupDelete(uint8_t *group);
    uint8_t *next;
    uint32_t flags;
    int32_t i;

    if (group->mode != 6) {
        if (group->type != 4)
            particleDeletePoly(p, 0);
        else if (group->player2 || gMultiPlayerFlag)
            particleDeletePoly(p, 1);
    }
    *(int16_t *)(p + 0x26) = -0x8000;
    next = group->first;
    numActiveParticles--;
    if (p == next) {
        if ((group->first = *(uint8_t **)(p + 0x1C)) == 0) {
            group->count = 0;
            D_80122510 = (group - particleGroupPool) / sizeof(SfParticleGroup);
            group->b2f = 0;
            group->player2 = 0;
            group->bias = 0;
            group->type = 5;
            if (fireLightGroup == (uint8_t *)group)
                fireLightGroup = 0;
            group->light = -1;
            group->limit = 0xFF;
            group->flags = 0;
            particleGroupDelete((uint8_t *)group);
        }
    } else {
        *(uint8_t **)(prev + 0x1C) = *(uint8_t **)(p + 0x1C);
    }
    flags = *(uint32_t *)(p + 0x20);
    i = p[0x29];
    *(uint8_t **)(p + 0x1C) = 0;
    if (flags & 0x1000000) {
        if ((flags & 0x6000000) == 0x2000000) {
            D_801332C0[i].cameras &= 2;
        } else {
            D_801332C0[i].cameras &= 1;
            numActiveParticles++;
        }
        if (D_801332C0[i].cameras == 0) {
            if (i < D_80122550 && D_801332C0[i].life == -0x8000)
                D_80122550 = i;
            D_801332C0[i + 1].life = -0x8000;
        }
    } else if (i < D_80122550 && !(flags & 0x6000000)) {
        D_80122550 = i;
    }
}

/* SF3 unit: particle_group_free | ParticleGroupFree */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_group_free.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleGroupFree(int *group)
{
    extern int *tracerGroup;
    extern int *shellGroup;
    extern void ParticleFree(int *, int, int);
    if (group == tracerGroup)
        tracerGroup = 0;
    if (group == shellGroup)
        shellGroup = 0;
    while (group[0])
        ParticleFree(group, group[0], 0);
}

/* SF3 unit: particle_pool_allocate | ParticlePoolAllocate */
#include "sf3/recovered.h"

/* ParticlePoolAllocate 0x8006F2F4 (968 bytes): SF2 prototype SYPHON.MAP name. Fresh C from the SF3
 * disassembly (copilot round 9). Takes a particle from the free pool and initialises it. Keys: the
 * packed colour/flags word is modelled with bitfields; built with -G8 for the gp-relative globals.
 * Field names are guesses. */
typedef struct SfPpPart {
    uint8_t pad00[0x1C];
    struct SfPpPart *link;
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[76 - 0x2A];
} SfPpPart;
typedef struct {
    uint8_t pad00[0x1C];
    SfPpPart *link;
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[116 - 0x2A];
} SfPpRec;
typedef struct {
    SfPpPart *first;
    uint8_t pad04[60 - 4];
} SfPpGroup;
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size)
{
    extern int32_t D_801224B4;
    extern int16_t numActiveGroups;
    extern int16_t numGroups;
    extern int16_t D_80122510;
    extern SfPpGroup *particleGroupPool;
    extern int32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t particleInitLife;
    extern int16_t D_80122550;
    extern SfPpRec D_801332C0[];
    extern void particleGroupAdd(uint8_t *group);
    SfPpGroup *found = 0;
    int32_t first = -1;
    SfPpPart *last = 0;
    SfPpPart *p;
    int32_t i;
    int32_t j;
    int32_t total;
    int32_t shift;
    uint32_t f;

    D_801224B4 = 0;
    if (flags == 0) {
        if (numActiveGroups < numGroups) {
            for (i = 0; i < numGroups; i++) {
                if (++D_80122510 >= numGroups)
                    D_80122510 = 0;
                if (particleGroupPool[D_80122510].first == 0) {
                    found = &particleGroupPool[D_80122510];
                    break;
                }
            }
        }
    } else {
        found = (SfPpGroup *)flags;
    }
    if (found != 0) {
        if (!(particleInitFlag & 0x200000) && count >= 4) {
            total = numActiveParticles + count;
            if (total >= 91) {
                shift = 1;
                if (count >= 9 && total >= 97)
                    shift = 2;
                count >>= shift;
                particleInitLife = (particleInitLife >> shift) | 1;
            }
        }
        for (i = D_80122550 & 0xFFFE; i < 119; i += 2) {
            if (D_801332C0[i].life != -0x8000 || D_801332C0[i].cameras != 0)
                continue;
            if (first < 0)
                first = i;
            else
                last->link = (SfPpPart *)&D_801332C0[i];
            if (size > 0 && count >= 3 && D_801332C0[i + 1].life == -0x8000) {
                p = (SfPpPart *)&D_801332C0[i];
                p->idx = i;
                p->active = 0;
                p->cameras = 3;
                for (j = 0; j < 2; j++) {
                    p->link = p + 1;
                    p = p + 1;
                    p->idx = i;
                    p->active = 1;
                    p->cameras = j + 1;
                }
                last = p;
                D_801224B4 += 2;
                count -= 3;
            } else {
                D_801332C0[i].active = 0;
                D_801332C0[i].cameras = 0;
                D_801332C0[i].idx = i;
                D_801224B4++;
                last = (SfPpPart *)&D_801332C0[i];
                if (--count <= 0)
                    break;
                if (D_801332C0[i + 1].life != -0x8000)
                    continue;
                last->link = (SfPpPart *)((uint8_t *)D_801332C0 + (i + 1) * 116);
                last = last->link;
                count--;
                D_801332C0[i + 1].active = 0;
                D_801332C0[i + 1].cameras = 0;
                D_801332C0[i + 1].idx = i + 1;
                D_801224B4++;
            }
            if (count <= 0)
                break;
        }
        if (first < 0)
            return 0;
        if (flags == 0) {
            last->link = 0;
            particleGroupAdd((uint8_t *)found);
        } else {
            last->link = found->first;
        }
        found->first = (SfPpPart *)&D_801332C0[first];
        if (D_80122550 < i)
            D_80122550 = i;
    }
    numActiveParticles += D_801224B4;
    return (uint8_t *)found;
}

/* SF3 unit: particle_emitter_point | ParticleInitEmitterPoint */
#include "sf3/recovered.h"

typedef struct SfParticlePoint16 {
    int32_t word[4];
} SfParticlePoint16;

extern uint32_t emitterType;
extern SfParticlePoint16 emitterPos1;

void ParticleInitEmitterPoint(const SfParticlePoint16 *point)
{
    emitterType = 0;
    emitterPos1 = *point;
}
/* SF3 unit: particle_init_emitter_mask | ParticleInitEmitterMask */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_init_emitter_mask.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleInitEmitterMask(int *position, int *mask)
{
    struct vec4 { int w[4]; };
    extern int emitterType;
    extern struct vec4 emitterMask;
    extern int emitterPos1[];
    emitterType = 1;
    emitterMask = *(struct vec4 *)mask;
    emitterPos1[0] = position[0] - (emitterMask.w[0] >> 1);
    emitterPos1[1] = position[1] - (emitterMask.w[1] >> 1);
    emitterPos1[2] = position[2] - (emitterMask.w[2] >> 1);
}

/* SF3 unit: particle_init_emitter_xz_plane | ParticleInitEmitterXZPlane */
#include "sf3/recovered.h"

void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, int32_t *size)
{
    struct v4 { int32_t v[4]; };
    extern void ParticleInitEmitterMask_l(int32_t *center, int32_t *mask) __asm__("ParticleInitEmitterMask");
    extern int32_t emitterType;
    extern struct v4 emitterPos1;
    extern struct v4 emitterPos2;
    extern int32_t emitterMask[];
    extern int32_t emitterLineSlope;
    int dx = p2[0] - p1[0];
    int dz = p2[2] - p1[2];

    if (dx == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = 0;
        mask[1] = size[1];
        mask[2] = size[2];
        center[0] = p1[0];
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = (p1[2] + p2[2]) >> 1;
        ParticleInitEmitterMask_l(center, mask);
    } else if (dz == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = size[0];
        mask[1] = size[1];
        mask[2] = 0;
        center[0] = (p1[0] + p2[0]) >> 1;
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = p1[2];
        ParticleInitEmitterMask_l(center, mask);
    } else {
        int slope = (dz << 8) / dx;
        emitterType = 3;
        emitterPos1 = *(struct v4 *)p1;
        emitterPos2 = *(struct v4 *)p2;
        emitterMask[0] = 127;
        emitterMask[1] = size[1];
        emitterLineSlope = slope;
    }
}

/* SF3 unit: particle_init_angle | ParticleInitAngle */
#include "sf3/recovered.h"

void ParticleInitAngle(uint32_t first, uint32_t second, uint32_t third)
{
    sf3_particle_angle.half_00 = (uint16_t)first;
    sf3_particle_angle.half_02 = (uint16_t)second;
    sf3_particle_angle.word_04 = third;
}

/* SF3 unit: particle_life_color_no_infrared | ParticleInitLifeColorNoInfrared */
#include "sf3/recovered.h"

void ParticleInitLifeColorNoInfrared(uint32_t life, uint32_t color)
{
    sf3_particle_life_color_word0 = life;
    sf3_particle_life_color_word1 = color;
    sf3_particle_life_color_word2 = 0;
    sf3_particle_life_color_word3 = 0;
}

/* SF3 unit: particle_life_color | ParticleInitLifeColor */
#include "sf3/recovered.h"

void ParticleInitLifeColor(uint32_t life, uint32_t color)
{
    uint16_t flags = ((SfCameraFlagsView *)gCameraArray)->flags;
    sf3_particle_life_color_word0 = life;
    if (flags & 0x10) {
        int32_t gray = (int32_t)((color >> 16) & 0xffu) +
                       ((int32_t)(color & 0xff00u) >> 8) +
                       (int32_t)(color & 0xffu);
        sf3_particle_life_color_word1 = (gray >> 2) << 8;
    } else {
        sf3_particle_life_color_word1 = color;
    }
    sf3_particle_life_color_word2 = 0;
    sf3_particle_life_color_word3 = 0;
}

/* SF3 unit: particle_init_life_color_fade | ParticleInitLifeColorFade */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_init_life_color_fade.c; names from the SF2 SYPHON.MAP. */

void ParticleInitLifeColorFade(int life, unsigned int color)
{
    extern int particleInitLife;
    extern int particleInitColor;
    extern int particleInitColorMask;
    extern int particleInitColorDelta;
    extern int Lzc(int);
    int c;
    int shift;
    particleInitLife = life;
    if (*(unsigned short *)(gCameraArray + 6) & 0x10)
        c = ((int)(((color >> 16) & 0xff) + ((int)(color & 0xff00) >> 8) + (color & 0xff)) >> 2) << 8;
    else
        c = color;
    particleInitColor = c;
    particleInitColorMask = 0;
    shift = 31 - Lzc(life);
    particleInitColorDelta = ((((c & 0xff0000) - ((c & 0xff0000) >> 2)) >> shift) & 0xff0000)
        | ((((c & 0xff00) - ((c & 0xff00) >> 2)) >> shift) & 0xff00)
        | ((((c & 0xff) - ((c & 0xff) >> 2)) >> shift) & 0xff);
}

/* SF3 unit: particle_direction_zero | ParticleInitDirection ParticleInitDirectionZero ParticleInitNegativeDirection */
#include "sf3/recovered.h"

typedef struct SfParticleVector3 {
    uint32_t word[3];
} SfParticleVector3;

/* sf3_particle_direction_vector is particleInitVel in the SF2 SYPHON.MAP. */
#define PARTICLE_SRA(value,bits) ((uint32_t)((int32_t)(value)>>(bits)))

void ParticleInitDirectionZero(void)
{
    sf3_particle_direction_word0 = 0;
    sf3_particle_direction_word1 = 0;
    sf3_particle_direction_vector[0] = 0;
    sf3_particle_direction_vector[1] = 0;
    sf3_particle_direction_vector[2] = 0;
}

void ParticleInitDirection(const SfParticleVector3 *direction, int32_t spread, uint32_t mode)
{
    uint32_t z, result;
    sf3_particle_direction_vector[0] = direction->word[0] - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[1] = direction->word[1] - PARTICLE_SRA(spread, 1);
    z = direction->word[2];
    sf3_particle_direction_word0 = PARTICLE_SRA(spread, 8);
    sf3_particle_direction_word1 = mode;
    result = z - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[2] = result;
}

void ParticleInitNegativeDirection(const SfParticleVector3 *direction, int32_t spread, uint32_t mode)
{
    uint32_t z, result;
    sf3_particle_direction_vector[0] = (0u - direction->word[0]) - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[1] = (0u - direction->word[1]) - PARTICLE_SRA(spread, 1);
    z = direction->word[2];
    sf3_particle_direction_word0 = PARTICLE_SRA(spread, 8);
    sf3_particle_direction_word1 = mode;
    result = (0u - z) - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[2] = result;
}

/* SF3 unit: particle_start | ParticleStart */
#include "sf2/recovered.h"

/* SF3 0x8006FB44 (SF2 0x8006D758): ParticleStart (SF2 SYPHON.MAP name). Ported from SF2
   src/recovered/sf2_sweep_round37.c; SF3 layout shift only: the particle list link is at +0x1C
   (SF2 +0xC), as in SF3 ParticleDisplayPolyFlat and ParticleInitEffectTexture. Allocates a particle group
   (freeing up to four idle groups and retrying on failure), seeds each
   particle from the emitter globals and builds its draw primitive. The
   particle colour is a 24-bit bitfield, which reproduces retail's
   read-mask-or store. */
void *ParticleStart(int32_t count, int32_t arg1, int32_t kind)
{
    typedef struct SfPsVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPsVec;
    typedef struct SfPsParticle {
        int32_t x; int32_t y; int32_t z; uint8_t pad0c[4]; int32_t vx; int32_t vy; int32_t vz;
        struct SfPsParticle *next; uint32_t rgb : 24; uint32_t code : 8; int16_t angle; int16_t life; int8_t spinDelta; uint8_t pad29;
        int16_t spin; int16_t half; uint8_t pad2e[2]; uint32_t prim[1];
    } SfPsParticle;
    typedef struct SfPsGroup {
        SfPsParticle *head; int32_t delta; uint32_t flags; uint8_t pad0c[24]; int16_t fade; uint16_t floorY;
        uint8_t pad28[2]; uint8_t lifeHalf; uint8_t radius; uint8_t pad2c[8]; int32_t arg1; int32_t kind;
        uint8_t pad3c[0];
    } SfPsGroup;
    typedef struct SfPsPoolEntry { SfPsParticle *head; uint8_t pad04[4]; uint32_t flags; uint8_t pad0c[48]; } SfPsPoolEntry;
    extern int rand(void);
    extern uint8_t sfPs_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int32_t sfPs_particleInitLife __asm__("particleInitLife");
    extern uint32_t sfPs_particleInitColor __asm__("particleInitColor");
    extern uint32_t sfPs_particleInitColorMask __asm__("particleInitColorMask");
    extern int32_t sfPs_particleInitColorDelta __asm__("particleInitColorDelta");
    extern int32_t sfPs_emitterLineSlope __asm__("emitterLineSlope");
    extern int32_t sfPs_emitterType __asm__("emitterType");
    extern int16_t sfPs_D_8011F784 __asm__("D_8011F784");
    extern int16_t sfPs_D_8011F786 __asm__("D_8011F786");
    extern int32_t sfPs_D_8011F788 __asm__("D_8011F788");
    extern int32_t sfPs_particleInitVelMask __asm__("particleInitVelMask");
    extern int32_t sfPs_particleInitVelShift __asm__("particleInitVelShift");
    extern uint16_t sfPs_particleInitRadius __asm__("particleInitRadius");
    extern uint16_t sfPs_particleFloorY __asm__("particleFloorY");
    extern uint32_t sfPs_particleInitFlag __asm__("particleInitFlag");
    extern uint8_t sfPs_D_8011F7FC __asm__("D_8011F7FC");
    extern SfPsPoolEntry *sfPs_particleGroupPool __asm__("particleGroupPool");
    extern int16_t sfPs_numGroups __asm__("numGroups");
    extern SfPsVec sfPs_emitterMask __asm__("emitterMask");
    extern SfPsVec sfPs_particleInitVel __asm__("particleInitVel");
    extern SfPsVec sfPs_emitterPos1 __asm__("emitterPos1");
    extern SfPsVec sfPs_emitterPos2 __asm__("emitterPos2");
    extern void *sfPs_gHwayTexture __asm__("gHwayTexture_8011468C");
    extern SfPsGroup *sfPs_ParticlePoolAllocate(int32_t count, int32_t a, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void sfPs_ParticleGroupFree(SfPsPoolEntry *group) __asm__("ParticleGroupFree");
    extern void sfPs_EGSDisplayBuildPoly3FT(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) __asm__("EGSDisplayBuildPoly3FT");
    extern void sfPs_EGSDisplayBuildPoly3F(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayBuildPoly3F");
    extern void sfPs_EGSTextureCreateSprite(void *texture, uint32_t *prim, int32_t w, int32_t h, int32_t u, int32_t v) __asm__("EGSTextureCreateSprite");
    extern void sfPs_EGSDisplayBuildLineF(uint32_t *prim, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfPs_EGSDisplayBuildLineG(uint32_t *prim, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
    extern void sfPs_particleAddPoly(SfPsParticle *p, int32_t sprite) __asm__("particleAddPoly");
    SfPsGroup *group;
    SfPsParticle *p;
    SfPsParticle *q;
    SfPsPoolEntry *entry;
    uint32_t *prim;
    int32_t n = count;
    int32_t shift;
    int32_t flags;
    int32_t tries;
    int32_t i;
    int32_t type;
    int32_t r0;
    int32_t r1;
    uint32_t rgb;
    int16_t spin;

    shift = (rand() & 1) + 2 + (n >> 5);
    flags = 0;
    if (kind < 3) {
        flags = -(sfPs_gMultiPlayerFlag == 0) & 0x4C;
    }
    group = sfPs_ParticlePoolAllocate(n, 0, flags);
    if (group == 0) {
        tries = 4;
        for (i = 0; i < sfPs_numGroups; i++) {
            entry = (SfPsPoolEntry *)(i * 60 + (int32_t)sfPs_particleGroupPool);
            if (!(entry->flags & 0x2000000) && entry->head != 0 && entry->head->life != -0x8000) {
                sfPs_ParticleGroupFree(entry);
                if (--tries <= 0) {
                    break;
                }
            }
        }
        if (tries != 4) {
            group = sfPs_ParticlePoolAllocate(count, 0, flags);
        }
    }
    if (group != 0) {
    if (sfPs_D_8011F7FC != 0) {
        n = 0;
    }
    p = group->head;
    group->radius = sfPs_particleInitRadius;
    group->arg1 = arg1;
    group->kind = kind;
    if (sfPs_gMultiPlayerFlag != 0) {
        sfPs_particleInitFlag |= 0x1000000;
    }
    group->flags = sfPs_particleInitFlag;
    group->lifeHalf = sfPs_particleInitLife >> 1;
    group->delta = sfPs_particleInitColorDelta;
    group->fade = -0x2916;
    group->floorY = sfPs_particleFloorY;
    while (p != 0) {
        q = p;
        if (sfPs_emitterType == 1) {
            p->x = sfPs_emitterPos1.x + (sfPs_emitterMask.x & rand());
            p->y = sfPs_emitterPos1.y + (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (sfPs_emitterMask.z & rand());
        } else if (sfPs_emitterType == 0) {
            p->x = sfPs_emitterPos1.x;
            p->y = sfPs_emitterPos1.y;
            p->z = sfPs_emitterPos1.z;
        } else {
            p->x = sfPs_emitterPos1.x + (rand() & sfPs_emitterMask.x) * (sfPs_emitterPos2.x - sfPs_emitterPos1.x) / sfPs_emitterMask.x;
            p->y = sfPs_emitterPos1.y - (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (((p->x - sfPs_emitterPos1.x) * sfPs_emitterLineSlope) >> 8);
        }
        if (sfPs_particleInitVelMask != 0) {
            q->vy = (sfPs_particleInitVel.y + ((sfPs_particleInitVelMask & rand()) << 8)) << sfPs_particleInitVelShift;
            q->vx = (sfPs_particleInitVel.x + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
            q->vz = (sfPs_particleInitVel.z + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
        } else {
            q->vx = sfPs_particleInitVel.x >> (12 - sfPs_particleInitVelShift);
            q->vy = sfPs_particleInitVel.y << sfPs_particleInitVelShift;
            q->vz = sfPs_particleInitVel.z >> (12 - sfPs_particleInitVelShift);
        }
        q->x += q->vx;
        q->y += q->vy >> 12;
        q->z += q->vz;
        if (sfPs_D_8011F7FC == 0) {
            q->life = sfPs_particleInitLife + (n-- >> shift);
        } else {
            n += sfPs_D_8011F7FC;
            q->life = n;
        }
        type = group->kind;
        if ((uint32_t)(type - 2) < 2) {
            prim = q->prim;
            if (sfPs_particleInitColorMask == 0) {
                q->rgb = sfPs_particleInitColor;
            } else {
                r0 = rand();
                r1 = rand();
                rgb = ((r0 & 0xFF) << 16) + ((r1 & 0xFF) << 8) + (rand() & 0xFF);
                q->rgb = sfPs_particleInitColor + (rgb & sfPs_particleInitColorMask);
            }
            q->angle = rand();
            spin = sfPs_D_8011F784 + ((sfPs_D_8011F786 & rand()) - (sfPs_D_8011F786 >> 1));
            q->spin = spin;
            q->half = (spin >> 1) + 0x800;
            q->spinDelta = (sfPs_D_8011F788 & rand()) - (sfPs_D_8011F788 >> 1);
            if (group->flags & 0x10000) {
                sfPs_EGSDisplayBuildPoly3FT(prim, sfPs_particleInitColor, 400, 0, 400, 0, 400, 0);
            } else {
                sfPs_EGSDisplayBuildPoly3F(prim, sfPs_particleInitColor, 400, 400, 400);
            }
            sfPs_particleAddPoly(q, 0);
        } else if (type == 4) {
            sfPs_EGSTextureCreateSprite(sfPs_gHwayTexture, q->prim, 0x80, 0x80, 0, 0);
            q->rgb = sfPs_particleInitColor;
            if (sfPs_gMultiPlayerFlag != 0) {
                sfPs_particleAddPoly(q, 1);
            }
        } else if (type == 0) {
            sfPs_EGSDisplayBuildLineF(q->prim, sfPs_particleInitColor, 400, 400);
            sfPs_particleAddPoly(q, 0);
        } else if (type == 1) {
            q->rgb = sfPs_particleInitColor;
            sfPs_EGSDisplayBuildLineG(q->prim, 0, 400, 400, sfPs_particleInitColor);
            sfPs_particleAddPoly(q, 0);
        }
        p = q->next;
    }
    }
    return group;
}

/* SF3 unit: particle_damage_delay | ParticleDamageDelay */
#include "sf3/recovered.h"

/* ParticleDamageDelay: SF2 SYPHON.MAP name by position (ParticleStart, ParticleDamageDelay, ParticleTaserRetract in both
 * games; SF3 484 vs SF2 480 bytes). Returns the hit delay (in frames) for game object id from the distance between its
 * weapon tip (WeaponGetTip) and pos: (distance - 512) >> 9, or distance >> 7 for object types 24 and 27, clamped at 0.
 * Returns 0 for type 16, for objects not in states 1/2 (+38), for non-player objects without bit 7 of their first
 * collision word, and for players in a vehicle/override mode (+540) using types 11, 20, 21, 22 or 38. */
/* Inline helper (name is a guess): weapon/damage types a player in mode +540 ignores. */
static inline uint8_t iParticleTypeIsShielded(int32_t type)
{
    return type == 22 || (uint32_t)(type - 20) < 2 || type == 11 || type == 38;
}

int32_t ParticleDamageDelay(int32_t id, int32_t *pos)
{
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info; /* name is a guess (second player info pointer) */
    extern void WeaponGetTip(uint8_t *gobj, int32_t *tip);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t type;
    int32_t tip[4];
    int32_t dist;
    int32_t delay;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info)
        type = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        type = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    if ((gobj == gPlayerInfo || gobj == gPlayer2Info) && *(int32_t *)(*(uint8_t **)(gobj + 32) + 540) != 0) {
        if (iParticleTypeIsShielded(type))
            return 0;
    }
    if (type == 16)
        return 0;
    if ((uint32_t)(gobj[38] - 1) >= 2)
        return 0;
    if (gobj != gPlayerInfo && gobj != gPlayer2Info && !(**(uint32_t **)(gobj + 28) & 0x80))
        return 0;
    WeaponGetTip(gobj, tip);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, pos, &dist);
    if (type != 24 && type != 27)
        delay = (dist - 512) >> 9;
    else
        delay = dist >> 7;
    if (delay < 0)
        delay = 0;
    return delay;
}
/* SF3 unit: particle_taser_retract | ParticleTaserRetract */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_taser_retract.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleTaserRetract(void)
{
    extern short particleTaserState;
    extern uint32_t mPointSrcLights[];
    if (particleTaserState != 3) {
        particleTaserState = 3;
        if (mPointSrcLights[1])
            EGSDisplayPointSourceOff(&mPointSrcLights[1]);
    }
}

/* SF3 unit: particle_taser_set_target | ParticleTaserSetTarget */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_taser_set_target.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleTaserSetTarget(int unused, int bone)
{
    extern char taserTargetBone;
    if (bone < 0)
        taserTargetBone = 0;
    else
        taserTargetBone = bone;
}

/* SF3 unit: particle_taser_get_destination | ParticleTaserGetDestination */
#include "sf3/recovered.h"

/* ParticleTaserGetDestination: SF2 SYPHON.MAP name by position (ParticleTaserSetTarget, ParticleTaserGetDestination in
 * both games; SF3 352 vs SF2 276 bytes). Fills dest with the point the taser wire runs to: the target model's bone
 * taserTargetBone (y negated; lowered by 8 unless in scope mode, else offset by taserTargetOffset), or - with no target
 * model - the sniper target point (scope mode) or the shooter's aim position (+20 -> +92). Global names other than
 * taserTargetBone are guesses. */
typedef struct {
    int32_t v[4];
} SfTaserVec4;

extern uint8_t taserTargetBone;
extern uint8_t taserScopeMode;     /* name is a guess */
extern uint8_t *taserShooterGobj;  /* name is a guess */
extern int32_t taserTargetOffset[]; /* name is a guess */
extern SfTaserVec4 *SniperGetTarget(uint8_t *gobj, int32_t *scratch);

void ParticleTaserGetDestination(uint8_t *target, int32_t *dest)
{
    int32_t tmp[2];
    uint8_t **bones;

    if (target != NULL && *(uint8_t **)(target + 8) != NULL
        && (bones = *(uint8_t ***)(*(uint8_t **)(target + 8) + 24)) != NULL) {
        uint8_t *bone = bones[taserTargetBone];

        dest[0] = *(int32_t *)(bone + 20);
        dest[1] = *(int32_t *)(bone + 24);
        dest[2] = *(int32_t *)(bone + 28);
        dest[1] = -dest[1];
        if (!taserScopeMode) {
            dest[1] -= 8;
        } else {
            dest[0] += taserTargetOffset[0];
            dest[1] += taserTargetOffset[1];
            dest[2] += taserTargetOffset[2];
        }
    } else if (taserScopeMode) {
        *(SfTaserVec4 *)dest = *SniperGetTarget(taserShooterGobj, tmp);
    } else {
        *(SfTaserVec4 *)dest = *(SfTaserVec4 *)(*(uint8_t **)(taserShooterGobj + 20) + 92);
    }
}
/* SF3 unit: particle_taser | ParticleTaser */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8007061C (796 bytes). ParticleTaser: SF2 prototype SYPHON.MAP name (0x8006B1C0, unique best opcode-shape twin,
 * ratio 0.894). Own SF3 reconstruction following the SF1 decomp's ParticleTaser (zm2283145 SF1 project,
 * src/recovered/counterpart_matches.c, SF1 0x8004D278). SF3 differences: the shooter gobj and the wire end point are
 * parameters; the target gobj comes from the gGobjArray pointer table; the target bone position only sets
 * taserTargetOffset (end point minus bone, zero without a target) and the wire is aimed and measured from the tip to
 * the end point; scope mode from the shooter's +0x20 record (+0x21C); particleInitFlag 0x2200020; ParticleStart(32, 4,
 * 1) returns the group (no separate pool allocation) with SF3's group fields (+47, +56, +36); the light switch also
 * sets mPointSrcLights; the player anim byte comes from shooter +0x14 (+0x48). Taser record names follow the SF1
 * placeholders (SfTaser*). */
void ParticleTaser(uint8_t *shooter, int32_t *pos)
{
    typedef struct SfTaserVec { int32_t x, y, z, pad; } SfTaserVec;
    typedef struct SfTaserBone { uint8_t pad_00[20]; int32_t x, y, z; } SfTaserBone;
    extern int16_t sfTaserTargetId[] __asm__("gTaserGobjID");
    extern uint8_t **sfTaserGobjs[] __asm__("gGobjArray");
    extern SfTaserVec SfTaserTip;
    extern SfTaserVec SfTaserTipStart;
    extern int32_t SfTaserDirection[4];
    extern int32_t taserTargetOffset[3];
    extern int16_t SfTaserLength;
    extern int16_t SfTaserLengthStart;
    extern int16_t SfTaserSegments;
    extern uint8_t *SfTaserGroup;
    extern uint8_t *taserShooterGobj;
    extern uint8_t SfTaserPlayerAnim;
    extern uint8_t taserScopeMode;
    extern uint8_t taserTargetBone;
    extern int16_t particleTaserState;
    extern int32_t particleInitFlag;
    extern int32_t D_80136974[];
    extern int32_t mPointSrcLights[];
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t sf_taser_fuzzy_distance(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sf_taser_point_params(void *light, int32_t scale, int32_t color) __asm__("EGSDisplayPointSourceParams");
    extern void sf_taser_point_on(void *light) __asm__("EGSDisplayPointSourceOn");
    extern void sf_taser_set_position(int32_t frame, int32_t relative, void *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(int32_t *dir, int32_t a1, int32_t a2);
    extern uint8_t *ParticleStart(int32_t count, int32_t kind, int32_t flags);
    SfTaserVec dir;
    SfTaserVec target;
    int32_t dist;
    uint8_t *gobj = 0;
    uint8_t *group;
    SfTaserBone *bone;
    int32_t mode;

    if (sfTaserTargetId[0] >= 0)
        gobj = sfTaserGobjs[0][sfTaserTargetId[0]];
    WeaponGetTip(shooter, &SfTaserTip.x);
    mode = *(int32_t *)(*(uint8_t **)(shooter + 0x20) + 0x21C);
    taserShooterGobj = shooter;
    taserScopeMode = mode;
    if (gobj != 0) {
        bone = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone];
        target.x = bone->x;
        target.y = bone->y;
        target.z = bone->z;
        target.y = -target.y;
        taserTargetOffset[0] = pos[0] - target.x;
        taserTargetOffset[1] = pos[1] - target.y;
        taserTargetOffset[2] = pos[2] - target.z;
    } else {
        taserTargetOffset[0] = 0;
        taserTargetOffset[1] = 0;
        taserTargetOffset[2] = 0;
    }
    dir.x = SfTaserTip.x - pos[0];
    dir.y = SfTaserTip.y - pos[1];
    dir.z = SfTaserTip.z - pos[2];
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    sf_taser_fuzzy_distance(&SfTaserTip, pos, &dist);
    if (dist > 2560)
        SfTaserSegments = 128;
    else
        SfTaserSegments = dist / 20;
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    SfTaserLength = dist >> 8;
    if (SfTaserLength < 0)
        SfTaserLength = 0;
    particleInitFlag = 0x2200020;
    SfTaserLengthStart = SfTaserLength;
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection(SfTaserDirection, 0, 0);
    group = ParticleStart(32, 4, 1);
    if (group != 0) {
        group[47] = 0;
        *(int32_t *)(group + 56) = 5;
        *(int16_t *)(group + 36) = 0;
        SfTaserTipStart = SfTaserTip;
        particleTaserState = 1;
        SfTaserGroup = group;
        sf_taser_set_position(D_80136974[11], 0, &SfTaserTip);
        sf_taser_point_params(D_80136974, 100, 0xFF0000);
        if (D_80136974[0] == 0) {
            sf_taser_point_on(D_80136974);
            mPointSrcLights[0] = 1;
        }
    }
    SfTaserPlayerAnim = *(uint16_t *)(*(uint8_t **)(shooter + 0x14) + 0x48);
}

/* SF3 unit: particle_update_taser | ParticleUpdateTaser */
#include <stdint.h>

/* ParticleUpdateTaser (SF3 0x80070938, 2712 bytes): per-frame update of the taser arc particle chain.
 * Name from the SF2 counterpart (SF2 0x8006B4A8 ParticleUpdateTaser; SF2 has no matched source for it).
 * Fresh SF3 C, finished from a Copilot draft (codex-aim-round26 particle_update_taser_draft-v14.c).
 * Natural C, no forcing. KEY: the wave magnitude is stored first and waveX is read back from it
 * ('SfTaserWaveMagnitude = segments * 2; waveX = SfTaserWaveMagnitude;'), which gives retail's v1 copy
 * and register numbering. Flags: --dont-force-G0 --expand-div, absolute externs gTaserGobjID, gGobjArray,
 * gSystemTick, gPlayerInfo. */

typedef struct { int32_t x, y, z, pad; } TaserVector;
typedef struct TaserParticle TaserParticle;
typedef struct {
    uint8_t pad00[4];
    int16_t depth;
    uint8_t pad06[6];
    uint32_t color0, xy0, color1, xy1;
} TaserLine;
struct TaserParticle {
    uint8_t pad00[28];
    TaserParticle *next;
    uint8_t pad20[6];
    int16_t life;
    uint8_t pad28[8];
    TaserLine line;
};
typedef struct {
    TaserParticle *first;
    uint8_t pad04[42];
    int8_t depthBias;
} TaserGroup;

extern int16_t particleTaserState;
extern uint8_t *taserShooterGobj;
extern int16_t gTaserGobjID;
extern uint8_t **gGobjArray;
extern uint8_t *gPlayerInfo[];
extern TaserVector SfTaserTip, SfTaserTipStart;
extern int32_t SfTaserDirection[4];
extern uint8_t D_80136974[];
extern TaserGroup *SfTaserGroup;
extern int16_t SfTaserLength, SfTaserLengthStart, SfTaserSegments;
extern int32_t SfTaserWaveMagnitude, SfTaserWaveDrift, SfTaserWavePhase;
extern int32_t gSystemTick;
extern uint8_t SfTaserPlayerAnim;
extern int16_t numActiveParticles;

extern void ParticleTaserGetDestination(uint8_t *target, TaserVector *out);
extern void GTEMath_VectorNormal(TaserVector *input, TaserVector *out);
extern int32_t rand(void);
extern void EGSDisplayPointSourceParams(void *light, int32_t radius, int32_t color);
extern void NPCSoundGobj(int32_t sound, int32_t id, int32_t arg, int32_t arg2);
extern int32_t rsin(int32_t angle);
extern int32_t rcos(int32_t angle);
extern void ParticleFree(TaserGroup *group, TaserParticle *particle, TaserParticle *previous);
extern void EGSDisplayTransformWorldToScreen(TaserVector *point, TaserVector *out);
extern void *ParticleHitWall(int32_t id, TaserVector *point, int32_t *direction, int32_t color);

void ParticleUpdateTaser(uint8_t *unusedGroup)
{
    TaserParticle *previous = 0;
    uint8_t *target = 0;
    int32_t color = 100;
    int32_t index = 0;
    TaserVector screen;
    TaserVector last;
    TaserVector point;
    TaserVector direction;
    TaserParticle *particle;
    TaserLine *line;
    int16_t remaining;
    int32_t x, y, z;
    int32_t arcPhase, arcStep;
    int32_t waveX, waveY;
    int32_t wavePhase, spiralPhase, waveStep;
    int32_t xAmplitude, yAmplitude;
    int32_t vertical, ripple, verticalRipple;
    int32_t oldDepth, depth, brightness;

    if (particleTaserState != 3 && *(int16_t *)(*(uint8_t **)(taserShooterGobj + 24) + 8) <= 0)
        particleTaserState = 3;
    if (gTaserGobjID >= 0)
        target = gGobjArray[gTaserGobjID];
    if (particleTaserState != 3)
        ParticleTaserGetDestination(target, &SfTaserTipStart);
    direction.x = SfTaserTip.x - SfTaserTipStart.x;
    direction.y = SfTaserTip.y - SfTaserTipStart.y;
    direction.z = SfTaserTip.z - SfTaserTipStart.z;
    GTEMath_VectorNormal(&direction, &direction);
    SfTaserDirection[0] = -direction.x >> 4;
    SfTaserDirection[1] = -direction.y >> 4;
    SfTaserDirection[2] = -direction.z >> 4;
    EGSDisplayPointSourceParams(D_80136974, rand() % 64 + 90, ((rand() & 127) + 127) << 16);
    particle = SfTaserGroup->first;
    point = SfTaserTip;
    remaining = SfTaserLengthStart;
    if (remaining > 0) {
        int32_t segments;
        remaining--;
        arcPhase = 512;
        arcStep = ((SfTaserLength - remaining) << 5) / SfTaserLength;
        segments = SfTaserSegments;
        SfTaserLengthStart = remaining;
        waveY = 0;
        SfTaserWaveMagnitude = segments * 2;
        waveX = SfTaserWaveMagnitude;
        SfTaserWaveDrift = 0;
        SfTaserWavePhase = 0;
        SfTaserTipStart.x = remaining * SfTaserTip.x / SfTaserLength + (SfTaserLength - remaining) * SfTaserTipStart.x / SfTaserLength;
        SfTaserTipStart.y = remaining * SfTaserTip.y / SfTaserLength + (SfTaserLength - remaining) * SfTaserTipStart.y / SfTaserLength;
        SfTaserTipStart.z = remaining * SfTaserTip.z / SfTaserLength + (SfTaserLength - remaining) * SfTaserTipStart.z / SfTaserLength;
        if (particleTaserState == 3) {
            SfTaserLengthStart = 0;
        } else if (remaining <= 0) {
            int32_t playerId;
            SfTaserWaveDrift = waveX + segments;
            if ((rand() & 3) == 0)
                SfTaserWaveDrift = -SfTaserWaveDrift;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&SfTaserTipStart, 480);
        }
    } else {
        if (particleTaserState == 1) {
            int32_t playerId;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&SfTaserTipStart, 480);
        }
        arcPhase = 512;
        arcStep = 32;
        if (SfTaserWaveMagnitude > 0)
            SfTaserWaveMagnitude -= SfTaserWaveMagnitude >> 4;
        if (SfTaserWaveDrift > 0)
            SfTaserWaveDrift -= SfTaserWaveMagnitude >> 4;
        waveX = SfTaserWaveMagnitude * rsin(SfTaserWavePhase) >> 12;
        waveY = SfTaserWaveDrift * rsin(SfTaserWavePhase) >> 12;
        SfTaserWavePhase += ((SfTaserSegments >> 1) << 12) / 360;
    }
    wavePhase = (gSystemTick & 127) * (128 - (SfTaserSegments >> 1));
    spiralPhase = wavePhase;
    waveStep = ((SfTaserSegments >> 2) << 12) / 360;
    while (particle != 0) {
        TaserParticle *next = particle->next;
        if (particleTaserState == 3) {
            if (--particle->life == 0) {
                ParticleFree(SfTaserGroup, particle, previous);
                SfTaserWaveDrift = 256;
            } else {
                previous = particle;
            }
        }
        if (particle->life != -32768) {
            line = &particle->line;
            if (index < 8) {
                xAmplitude = waveX;
                yAmplitude = waveY / (8 - index);
            } else if (index >= 30 && particleTaserState == 2) {
                xAmplitude = waveX >> ((index - 29) * 2);
                yAmplitude = waveY >> ((index - 29) * 2);
            } else {
                xAmplitude = waveX;
                yAmplitude = waveY;
            }
            last = point;
            x = (31 - index) * SfTaserTip.x / 31 + index * SfTaserTipStart.x / 31;
            y = (31 - index) * SfTaserTip.y / 31 + index * SfTaserTipStart.y / 31;
            z = (31 - index) * SfTaserTip.z / 31 + index * SfTaserTipStart.z / 31;
            arcPhase += arcStep;
            point.x = x + ((yAmplitude / 16) * rsin(spiralPhase) >> 12);
            point.z = z + ((yAmplitude / 16) * rcos(spiralPhase) >> 12);
            vertical = xAmplitude * (rsin(arcPhase) - rsin(512)) >> 12;
            ripple = yAmplitude * rsin(wavePhase) >> 12;
            verticalRipple = ripple / 16;
            wavePhase += waveStep;
            spiralPhase += waveStep * 2;
            point.y = y + (vertical + verticalRipple);
            line->color0 = ((color << 16) + (color << 8) + color) | 0x50000000;
            brightness = vertical + ripple;
            if (brightness <= 0) {
                color = (brightness >> 1) + 100;
            } else {
                color = brightness + 100;
                if (color >= 201)
                    color = 255;
            }
            if (color < 0)
                color = 0;
            line->color1 = (color << 16) + (color << 8) + color;
            EGSDisplayTransformWorldToScreen(&last, &screen);
            oldDepth = screen.z;
            if (oldDepth > 0) {
                line->xy0 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                EGSDisplayTransformWorldToScreen(&point, &screen);
                if (screen.z > 0) {
                    int32_t depthSum, depthBias;
                    line->xy1 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                    depthSum = screen.z + oldDepth;
                    depthBias = SfTaserGroup->depthBias - 16;
                    depth = depthSum >> 3;
                    depth -= depthSum >> 5;
                    depth += depthBias;
                    if (depth < 0)
                        depth = 0;
                    line->depth = depth;
                } else {
                    line->xy0 = line->xy1 = 0x04000400;
                }
            } else {
                line->xy0 = line->xy1 = 0x04000400;
            }
            previous = particle;
        }
        particle = next;
        index++;
    }
    if (SfTaserGroup->first == 0)
        particleTaserState = 0;
    else if (particleTaserState == 2 && SfTaserPlayerAnim != 25 && numActiveParticles < 96)
        ParticleHitWall(-1, &point, SfTaserDirection, 0xFFC8C8);
}

/* SF3 unit: particle_tracer | ParticleTracer */
#include "sf2/recovered.h"

/* ParticleTracer (SF3 US 0x800713D0, adapted from MIT SF2 Matcher F): muzzle effects for one shot. An NPC shooter gets a
 * tracer line from the weapon tip towards the target every 'rate'-th shot; a player shooter ejects a shell from
 * bone 8 with a randomised velocity, shaded by the sector light.
 * SfTrPos / SfTrAxis are the two bone helpers (translation with y flipped; second column of the y-flipped bone
 * matrix). They take the vector by pointer: inlined with a constant argument their stores use the constant
 * address directly, while the caller's own accesses to the same globals go through an address register - which
 * is why retail reloads tip.y / dir through s5 / s1 right after those stores. Struct and field names are local
 * guesses (offset-named where unknown). */

/* ParticleTracer: tracer line for NPC shots, ejected shell for player shots */
typedef struct SfTrVec { int32_t x, y, z, pad; } SfTrVec; typedef struct SfTrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTrMat; static inline void SfTrPos(SfTrMat *f, SfTrVec *v) { v->x = f->t[0]; v->y = f->t[1]; v->z = f->t[2]; v->y = -v->y; } static inline void SfTrAxis(SfTrMat *m, SfTrVec *v) { SfTrMat mt; mt.m[0][0] = m->m[0][0]; mt.m[0][1] = -m->m[0][1]; mt.m[0][2] = m->m[0][2]; mt.m[1][0] = -m->m[1][0]; mt.m[1][1] = m->m[1][1]; mt.m[1][2] = -m->m[1][2]; mt.m[2][0] = m->m[2][0]; mt.m[2][1] = -m->m[2][1]; mt.m[2][2] = m->m[2][2]; v->x = mt.m[0][1]; v->y = mt.m[1][1]; v->z = mt.m[2][1]; } void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused)
{
    /* FORCED: one empty asm statement in the shell arm (scheduler barrier before light9 = light * 9); marked at the site. Typed extern aliases retain the local particle layouts */
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; })
    typedef struct SfTrAnim {
        int32_t active;
        uint8_t pad_04[8];
        SfTrMat *frame;
        uint8_t pad_10[8];
        SfTrMat **frames;
        int16_t *light;
    } SfTrAnim;
    typedef struct SfTrNpcInfo { uint8_t pad_00[58]; uint8_t shots; } SfTrNpcInfo;
    typedef struct SfTrNpc { uint32_t flags; uint8_t pad_04[4]; SfTrNpcInfo *info; } SfTrNpc;
    typedef struct SfTrGobj {
        uint8_t type;
        uint8_t pad_01;
        int16_t id;
        uint8_t pad_04[4];
        SfTrAnim *anim;
        uint8_t pad_0c[4];
        void *bits;
        uint8_t pad_14[8];
        SfTrNpc *npc;
        uint8_t *player;
        uint8_t pad_24[2];
        uint8_t state;
    } SfTrGobj;
    typedef struct SfTrParticle {
        int32_t x, y, z;
        uint8_t pad_0c[4];
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color : 24;
        uint32_t code : 8;
        int16_t seed;
        int16_t life;
        int8_t flag;
        uint8_t pad_29;
        int16_t wy;
        int16_t wz;
        uint8_t pad_2e[2];
        uint32_t prim[10];
        int16_t wx;
        uint8_t pad_5a[10];
        int16_t frames;
    } SfTrParticle;
    typedef struct SfTrGroup {
        SfTrParticle *head;
        uint8_t pad_04[4];
        int32_t unk08;
        uint8_t pad_0c[24];
        int16_t wind;
        int16_t floor;
        uint8_t pad_28[6];
        uint8_t fade;
        uint8_t pad_2f[5];
        int32_t update;
        int32_t draw;
    } SfTrGroup;
    typedef struct SfTrWpn { uint8_t pad_00[16]; uint32_t pad_bits : 3; uint32_t rate : 3; uint32_t rest : 26; uint8_t pad_14[16]; } SfTrWpn;
    extern SfTrGobj *gPlayerInfo_ __asm__("gPlayerInfo");
    extern SfTrGobj *sf_gPlayer2Info_ __asm__("sf_gPlayer2Info");
    extern uint8_t *gameObjectsInfo;
    extern SfTrWpn gWeaponInfo_[] __asm__("gWeaponInfo");
    extern SfTrVec D_8012FBDC __asm__("tracerAxis");
    extern SfTrVec D_8012FBEC __asm__("tracerTip");
    extern struct SfTrMenu { uint16_t flags; } MenuGlobal_80120906 __asm__("D_80123666");
    extern int16_t numActiveParticles;
    extern int16_t particleFloorY;
    extern SfTrGroup *tracerGroup;
    extern SfTrGroup *shellGroup;
    extern void WeaponGetTip_(SfTrGobj *gobj, SfTrVec *tip) __asm__("WeaponGetTip");
    extern void GTEMath_VectorNormal_(SfTrVec *in, SfTrVec *out) __asm__("GTEMath_VectorNormal");
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(SfTrVec *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern SfTrGroup *ParticlePoolAllocate_(int32_t count, SfTrGroup *group, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void EGSDisplayBuildLineG_(uint32_t *prim, int32_t a, int32_t w, int32_t h, uint32_t color) __asm__("EGSDisplayBuildLineG");
    extern void EGSDisplayBuildLineF_(uint32_t *prim, uint32_t color, int32_t w, int32_t h) __asm__("EGSDisplayBuildLineF");
    extern void particleAddPoly_(SfTrParticle *p, int32_t flags) __asm__("particleAddPoly");
    extern int rand(void);
#define g ((SfTrGobj *)gobj)
    int32_t id = g->id;
    int32_t weapon;
    int32_t dist;
    int32_t steps;
    int32_t rate;
    int32_t shots;
    SfTrGroup *grp;
    SfTrParticle *p;
    SfTrNpc *npc;
    uint32_t *prim;

    if (g == gPlayerInfo_ || g == sf_gPlayer2Info_)
        weapon = *(int32_t *)(g->player + 228);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + id * 76 + 36) & 0x3f;
    if (weapon == 29 || weapon == 23 || weapon == 28 || weapon == 30)
        return;
    if (g != gPlayerInfo_ && g != sf_gPlayer2Info_) {
        if (weapon == 16)
            return;
        if ((uint32_t)(g->state - 1) < 2 && g->anim->active != 0 && (g->npc->flags & 0x80)) {
            WeaponGetTip_(g, &D_8012FBEC);
        } else if (gameObjectsInfo[id * 76 + 42] == 24) {
            SfTrPos(g->anim->frame, &D_8012FBEC);
            weapon = g->type;
        } else {
            return;
        }
        D_8012FBDC.x = D_8012FBEC.x - target[0];
        D_8012FBDC.y = D_8012FBEC.y - target[1];
        D_8012FBDC.z = D_8012FBEC.z - target[2];
        GTEMath_VectorNormal_(&D_8012FBDC, &D_8012FBDC);
        EGSGeometry_GetFuzzyDistancePoint2Point_(&D_8012FBEC, target, &dist);
        D_8012FBDC.x = -D_8012FBDC.x >> 3;
        D_8012FBDC.y = -D_8012FBDC.y >> 3;
        D_8012FBDC.z = -D_8012FBDC.z >> 3;
        steps = (dist - 512) >> 9;
        if (g->npc != 0 && (g->npc->flags & 0x80)) {
            rate = (*(uint32_t *)((uint8_t *)&gWeaponInfo_[weapon] + 16) >> 3) & 7;
            shots = g->npc->info->shots;
        } else {
            rate = (*(uint32_t *)((uint8_t *)&gWeaponInfo_[weapon] + 16) >> 3) & 7;
            shots = rate;
        }
        if (steps >= 0 && g != gPlayerInfo_ && g != sf_gPlayer2Info_ && rate > 0 && shots % rate == 0) {
            grp = ParticlePoolAllocate_(1, tracerGroup, 0);
            if (grp != 0) {
                grp->update = 3;
                p = grp->head;
                grp->draw = 5;
                p->vx = D_8012FBDC.x;
                p->vy = D_8012FBDC.y << 12;
                tracerGroup = grp;
                p->vz = D_8012FBDC.z;
                grp->fade = 0;
                D_8012FBEC.x = target[0] - steps * D_8012FBDC.x;
                D_8012FBEC.y = target[1] - steps * D_8012FBDC.y;
                D_8012FBEC.z = target[2] - steps * D_8012FBDC.z;
                p->wx = D_8012FBEC.x - D_8012FBDC.x;
                p->wy = D_8012FBEC.y - D_8012FBDC.y;
                p->wz = D_8012FBEC.z - D_8012FBDC.z;
                p->life = steps + 2;
                p->x = D_8012FBEC.x;
                p->y = D_8012FBEC.y;
                p->z = D_8012FBEC.z;
                p->color = 0x96C8;
                prim = p->prim;
                if (MenuGlobal_80120906.flags & 0x10)
                    p->color = 0x9600;
                EGSDisplayBuildLineG_(prim, 0, 400, 400, p->color);
                particleAddPoly_(p, 0);
            }
        }
    } else if (numActiveParticles < 90 && *(int32_t *)(g->player + 540) == 0 && !BIT_ARRAY_TEST(g->bits, 0x24)
               && !(MenuGlobal_80120906.flags & 0x10) && weapon != 11) {
        int32_t light;
        int32_t light9;
        int32_t tmp;
        int32_t c;
        int16_t *l = g->anim->light;

        light = (l[2] + l[3] + l[4]) >> 1;
        if (light > 4096)
            light = 4096;
        SfTrPos(g->anim->frames[8], &D_8012FBEC);
        D_8012FBEC.y += 8;
        SfTrAxis(g->anim->frames[8], &D_8012FBDC);
        D_8012FBDC.x = -D_8012FBDC.x;
        D_8012FBDC.z = -D_8012FBDC.z;
        tmp = D_8012FBDC.z << 3;
        D_8012FBDC.y = -D_8012FBDC.y;
        /* FORCED: empty asm statement = scheduler barrier (no instruction). Without it sched1 floats the light
         * shift (priority 1) above both rand() calls into the matrix copy; retail keeps 'light * 9' right before
         * the first rand() and 'light9 >> 8' right after the second. */
        __asm__("");
        light9 = light * 9;
        D_8012FBDC.y = (rand() & 0x1FFF) | 0x8000;
        D_8012FBDC.z = (rand() & 0x1FFF) - (D_8012FBDC.x << 3);
        light = light9 >> 8;
        D_8012FBDC.x = tmp + (rand() & 0x1FFF);
        grp = ParticlePoolAllocate_(1, shellGroup, 0);
        if (grp != 0) {
            SfTrVec hand;
            int32_t floor = particleFloorY;

            p = grp->head;
            SfTrPos(g->anim->frames[7], &hand);
            shellGroup = grp;
            if (hand.y + 32 < floor)
                floor = hand.y + 32;
            grp->wind = -0x2916;
            grp->floor = floor;
            grp->unk08 = 0;
            grp->update = 5;
            grp->draw = 5;
            p->x = D_8012FBEC.x;
            p->y = D_8012FBEC.y;
            p->z = D_8012FBEC.z;
            p->life = 60;
            p->vx = D_8012FBDC.x >> 12;
            p->vy = D_8012FBDC.y;
            p->vz = D_8012FBDC.z >> 12;
            p->seed = rand() & 0x7FF;
            p->flag = -1;
            p->frames = 7;
            c = light9 >> 10;
            EGSDisplayBuildLineF_(p->prim, (c << 16) + ((light - c) << 8) + light, 400, 400);
            particleAddPoly_(p, 0);
        }
    }
#undef g
#undef BIT_ARRAY_TEST
}


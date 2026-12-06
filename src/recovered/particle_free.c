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

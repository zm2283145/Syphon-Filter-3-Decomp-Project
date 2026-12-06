#include "sf3/recovered.h"

/* SF3 MAIN 0x80078B94 (768 bytes). ParticleUpdateShell: SF2 prototype SYPHON.MAP name (0x80073450, unique best opcode-
 * shape twin, ratio 1.000). Own SF3 reconstruction from the retail code. Ejected shell casings: counts down each
 * particle's life (not on the second-player pass) and frees it at zero; projects the particle and a tail point offset
 * along its spin angle (inline cosTable sin/cos) into the line poly (the second player's poly copy when
 * player2UpdateFlag is set) with a depth from the group bias; off-screen particles are freed in single player or
 * parked at 0x4000400 in multiplayer; otherwise spins, moves, applies gravity to vy and frees the particle
 * (remembering it in D_801224B8) once it falls below the group floor. Clears D_8012252C when the group ends up empty. */
typedef struct {
    uint8_t *first;
    int32_t step;
    uint32_t flags;
    uint8_t pad0c[0x24 - 0x0C];
    int16_t gravity;
    int16_t floor;
    uint8_t pad28[6];
    int8_t bias;
} SfShellGroup;
typedef struct SfShellParticle {
    int32_t x, y, z, w;
    int32_t vx, vy, vz;
    struct SfShellParticle *next;
    uint32_t colour;
    int16_t angle;
    int16_t life;
    int8_t spin;
    uint8_t index;
    uint8_t pad2a[6];
    uint8_t poly[0x44];
} SfShellParticle;
void ParticleUpdateShell(SfShellGroup *group)
{
    typedef struct { int32_t x, y, z, pad; } SfShellVec;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern SfShellParticle *D_801224B8;
    extern int32_t D_8012252C;
    extern void EGSDisplayTransformWorldToScreen(void *world, SfShellVec *screen);
    extern void ParticleFree(SfShellGroup *group, SfShellParticle *p, SfShellParticle *prev);
    extern void particleUpdatePolyCamera2(SfShellParticle *p);
    SfShellVec s;
    SfShellVec tail;
    SfShellParticle *p;
    SfShellParticle *prev = 0;
    SfShellParticle *next;
    SfShellParticle *q;
    uint8_t *poly;
    int32_t depth;
    int32_t bias;

    for (p = (SfShellParticle *)group->first; p != 0; p = next) {
        next = p->next;
        q = p;
        if (!player2UpdateFlag)
            p->life--;
        if (p->life == 0) {
            ParticleFree(group, p, prev);
            continue;
        }
        poly = p->poly;
        tail.x = p->x + (cosTable[(p->angle >> 7) & 31] >> 10);
        tail.y = p->y;
        tail.z = p->z + (-cosTable[((p->angle + 1024) >> 7) & 31] >> 10);
        if (player2UpdateFlag)
            poly = camera2Particle + p->index * 96 + 4;
        EGSDisplayTransformWorldToScreen(p, &s);
        if (s.z > 0) {
            *(int32_t *)(poly + 0x14) = -(s.y << 16) + (uint16_t)s.x;
            EGSDisplayTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                *(int32_t *)(poly + 0x10) = -(s.y << 16) + (uint16_t)s.x;
                depth = (s.z >> 2) - (s.z >> 4) + (bias = group->bias - 16);
                if (depth < 0)
                    depth = 0;
                *(int16_t *)(poly + 4) = depth;
            }
        }
        if (s.z <= 0) {
            if (!gMultiPlayerFlag) {
                ParticleFree(group, q, prev);
            } else {
                *(int32_t *)(poly + 0x10) = *(int32_t *)(poly + 0x14) = 0x4000400;
                prev = p;
            }
        } else if (!player2UpdateFlag) {
            p->angle += p->spin;
            p->x += p->vx;
            p->vy += group->gravity;
            p->y += p->vy >> 12;
            p->z += p->vz;
            if (p->y < group->floor) {
                ParticleFree(group, p, prev);
                D_801224B8 = p;
            } else {
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
    }
    if (group->first == 0)
        D_8012252C = 0;
}

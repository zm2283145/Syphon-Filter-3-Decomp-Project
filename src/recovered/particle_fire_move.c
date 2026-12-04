/* ParticleFireMove: names from the SF2 prototype SYPHON.MAP (0x8006DE34); ParticleGroup layout is a guess. */
#include <stdint.h>
#include <stddef.h>

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct {
    uint8_t pad0[8];
    int32_t flags;
    int16_t pos[3];
    int16_t vel[3];
} ParticleGroup; /* layout guess */

extern ParticleGroup *ParticleFindGroup(short id);

void ParticleFireMove(short id, VECTOR *pos)
{
    ParticleGroup *group = ParticleFindGroup(id);

    if (group != NULL) {
        group->flags |= 0x4000000;
        group->vel[0] = (group->vel[0] + (pos->vx - group->pos[0])) >> 1;
        group->vel[1] = (group->vel[1] + (pos->vy - group->pos[1])) >> 1;
        group->vel[2] = (group->vel[2] + (pos->vz - group->pos[2])) >> 1;
        group->pos[0] = pos->vx;
        group->pos[1] = pos->vy;
        group->pos[2] = pos->vz;
    }
}


#include "sf3/recovered.h"

typedef struct { int32_t vx, vy, vz, pad; } SfFwVec;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFwMatrix;

/* ParticleFireWaveDeath: SF2 SYPHON.MAP name (prototype 0x8006E7D4, 624 bytes in both). Death fire wave in front of the
 * camera: from the camera matrix (translation, forward column) it places a row of three fire bursts on the floor
 * (particleFloorY) across the view, each a type-8 flame (life 16, grey) plus, between bursts, a type-9 white flash
 * rising 160 above the floor; sets particleFireWaveFlag and flashes the display for 100 ticks. */
void ParticleFireWaveDeath(void)
{
    extern SfFwMatrix **camera;
    extern uint8_t particleFireWaveFlag;
    extern int16_t particleFloorY;
    extern int32_t particleInitFlag;
    extern void ParticleInitEmitterPoint(SfFwVec *point);
    extern void ParticleInitDirection(SfFwVec *dir, int32_t a, int32_t b);
    extern uint8_t *ParticleInitEffectTexture(int32_t type, int32_t color, int32_t flags);
    extern void EGSDisplaySetFlashTime(int32_t time);
    SfFwVec pos;
    SfFwVec dir;
    SfFwVec step;
    SfFwVec tmp;
    int32_t i;
    uint8_t *p;
    SfFwMatrix *m;
    SfFwMatrix *r;

    m = *camera;
    pos.vx = m->t[0];
    pos.vy = m->t[1];
    pos.vz = m->t[2];
    pos.vy = -pos.vy;
    r = *camera;
    particleFireWaveFlag = 1;
    dir.vx = r->m[0][2];
    dir.vy = r->m[1][2];
    dir.vz = r->m[2][2];
    dir.vy = -dir.vy;
    pos.vx += (dir.vx >> 2) - (dir.vx >> 3);
    pos.vy = particleFloorY;
    step.vz = dir.vx >> 4;
    dir.vx = -dir.vx >> 7;
    dir.vy = 0x14000;
    pos.vz += (dir.vz >> 2) - (dir.vz >> 3);
    step.vx = -(dir.vz >> 4);
    pos.vx -= step.vx;
    pos.vz -= step.vz;
    dir.vz = -dir.vz >> 7;
    for (i = 0; i < 3; i++) {
        if (i != 0) {
            tmp.vx = pos.vx - (step.vx >> 1);
            tmp.vz = pos.vz - (step.vz >> 1);
            tmp.vy = pos.vy + 160;
            ParticleInitEmitterPoint(&tmp);
            tmp.vx = 0;
            tmp.vz = 0;
            tmp.vy = 0x14000;
            ParticleInitDirection(&tmp, 0, 0);
            ParticleInitLifeColorNoInfrared(16, 0xFFFFFF);
            particleInitFlag = 0;
            p = ParticleInitEffectTexture(9, 0xFFFF, -1);
            if (p != 0) {
                *(int8_t *)(p + 46) = -30;
                *(int16_t *)(p + 24) = 0;
                *(int16_t *)(p + 26) = 0;
                *(int16_t *)(p + 28) = 0;
                *(uint32_t *)(p + 4) = 0x800000FF;
                *(uint32_t *)(p + 8) |= 0x1000;
            }
        }
        ParticleInitEmitterPoint(&pos);
        ParticleInitDirection(&dir, 0, 0);
        ParticleInitLifeColorNoInfrared(16, 0x808080);
        particleInitFlag = 0;
        p = ParticleInitEffectTexture(8, 0x2000, -1);
        if (p != 0) {
            *(int8_t *)(p + 46) = -127;
            *(uint32_t *)(p + 4) = 0x8000FF00;
            *(int16_t *)(p + 24) = 0;
            *(int16_t *)(p + 26) = 0;
            *(int16_t *)(p + 28) = 0;
            *(uint32_t *)(p + 8) &= ~0x10;
        }
        pos.vx += step.vx;
        pos.vz += step.vz;
    }
    EGSDisplaySetFlashTime(100);
}

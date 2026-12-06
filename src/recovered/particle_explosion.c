#include "sf3/recovered.h"

/* SF3 MAIN 0x80072914 (660 bytes). ParticleExplosion: SF2 prototype SYPHON.MAP name (0x8006D488, opcode-shape ratio 0.961, best
 * candidate). Own SF3 reconstruction from the retail code (the SF1 decomp's ParticleExplosion, SF1 0x8004F6DC, served
 * only as orientation: the SF3 routine is a different effect). Grey 16-frame life, emitter at pos, direction (0,
 * size>>7, 0) from the shared splash direction constant; effect texture 4 (flags 0x80000A0A) then texture 3 at twice
 * the size with depth bias 16. For big explosions plays song 0x13 at pos and, for id 666 at more than 0x500 from the
 * camera eye and with fewer than 66 active particles, adds two random debris bursts (texture 7, size 0x1000/(10..17),
 * direction y from particleMakeMask, random fade 8..39). Returns the last group. The third parameter is unused, as in
 * SF1. */
struct vec4 { int32_t x, y, z, pad; };
uint8_t *ParticleExplosion(int32_t id, int32_t *pos, int32_t unused, int32_t size, int32_t big)
{
    extern struct vec4 sf_splash_direction_8010a810;
    extern uint32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t **camera;
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(struct vec4 *dir, int32_t spread, int32_t mode);
    extern uint8_t *ParticleInitEffectTexture(int32_t type, int32_t size, int32_t flags);
    extern void SysPlaySong(int32_t song, int32_t id, int32_t a, int32_t *pos);
    extern int32_t particleMakeMask(int32_t v);
    extern int32_t rand(void);
    struct vec4 dir = sf_splash_direction_8010a810;
    struct vec4 eye;
    int32_t dist;
    uint8_t *group;
    int32_t up;
    int32_t i;
    int32_t n;
    int32_t *cm;

    ParticleInitLifeColorNoInfrared(16, 0x808080);
    ParticleInitEmitterPoint(pos);
    up = size >> 7;
    dir.y = up;
    particleInitFlag = 0;
    ParticleInitDirection(&dir, 0, 0);
    group = ParticleInitEffectTexture(4, size, -1);
    if (group != 0) {
        *(uint32_t *)(group + 4) = 0x80000A0A;
        dir.y = up;
        ParticleInitDirection(&dir, 0, 0);
        group = ParticleInitEffectTexture(3, size * 2, -1);
        if (group != 0)
            group[0x2E] = 16;
        if (big) {
            SysPlaySong(1, 0x13, 0, pos);
            cm = *camera;
            eye.x = cm[5];
            eye.y = cm[6];
            eye.z = cm[7];
            eye.y = -eye.y;
            EGSGeometry_GetFuzzyDistancePoint2Point(&eye.x, pos, &dist);
            if (id == 666 && dist > 0x500 && numActiveParticles + 24 < 90) {
                for (i = 0; i < 2; i++) {
                    dir.x = (rand() & 0x1F) - 15;
                    dir.z = (rand() & 0x1F) - 15;
                    n = 0x1000 / ((rand() & 7) + 10);
                    dir.y = (n + (particleMakeMask(n) & rand())) >> 4;
                    ParticleInitDirection(&dir, 0, 0);
                    group = ParticleInitEffectTexture(7, n, -1);
                    if (group != 0) {
                        *(uint32_t *)(group + 4) = (((rand() & 0x1F) + 8) << 8) | 0x80000008;
                        *(int16_t *)(group + 0x14) = 2;
                    }
                }
            }
        }
    }
    return group;
}

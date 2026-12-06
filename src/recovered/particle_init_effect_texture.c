#include "sf3/recovered.h"

/* SF3 MAIN 0x80072360 (800 bytes). ParticleInitEffectTexture: SF2 prototype SYPHON.MAP name. Port of SF2
 * claude/sf2-match-main 10ddc48 ParticleInitEffectTexture (src/recovered/sf2_claude_main_r17.c, SF2 retail twin, 800
 * bytes); SF3 layout shift only: particle next pointer at +0x1C (SF2 +0xC); SF3 symbol names particleEffectTexture,
 * D_801224B4, sf_func_80076778. starts an effect group from the 12-byte effect table D_80114C98[type] (flags OR'd into
 * particleInitFlag for the call, count, base and random mask): size byte (size/64 + size/128), type, per-particle
 * random spin (rand << 12), life base + (mask & rand) scaled by D_8011F764 / count and a staggered start,
 * func_80074288 init; emitter position, and unless life < 0 without flag 0x1000 the initial velocity plus wind
 * (clipped to size*base/count/2 unless flag 0x10000000) for wind-affected groups (0x8000); life, zero +4 and -8 at
 * +0x2E. Restores particleInitFlag. Fresh C */
uint8_t *ParticleInitEffectTexture(int32_t type, int32_t size, int32_t life)
{
    typedef struct SfEffectInfo { uint32_t flags; uint8_t b4, count, base, mask; uint32_t pad; } SfEffectInfo;
    typedef struct SfFxVec { int32_t x, y, z, pad; } SfFxVec;
    extern SfEffectInfo particleEffectTexture[];
    extern int32_t particleInitFlag;
    extern int32_t D_801224B4;
    extern SfFxVec emitterPos1;
    extern SfFxVec particleInitVel;
    extern SfFxVec particleWind;
    extern uint8_t *ParticleStart(int32_t count, int32_t a, int32_t b);
    extern void sf_func_80076778(uint8_t *p, int32_t type);
    extern void EGSMathFIX_VectorClipToLength(SfFxVec *in, uint32_t len, SfFxVec *out);
    SfFxVec w;
    SfEffectInfo *e;
    int32_t saved;
    uint8_t *g;
    uint8_t *p;
    int32_t i;
    int32_t a;
    int32_t sh;
    int32_t n;
    int32_t q;

    e = &particleEffectTexture[type];
    saved = particleInitFlag;
    particleInitFlag = saved | e->flags;
    g = ParticleStart(e->count, 0, 4);
    if (g != 0) {
        i = 0;
        p = *(uint8_t **)g;
        g[0x2b] = (size >> 6) + (size >> 7);
        g[0x32] = type;
        g[0x2d] = 0;
        *(int16_t *)(g + 0x24) = 0;
        while (p != 0) {
            i++;
            *(int32_t *)(p + 0x50) = rand() << 12;
            n = e->base + (e->mask & rand());
            q = n * D_801224B4;
            *(int16_t *)(p + 0x64) = n;
            n = q / e->count;
            *(int16_t *)(p + 0x24) = type;
            *(int16_t *)(p + 0x64) = n;
            *(int16_t *)(p + 0x26) = (int16_t)n * i / D_801224B4 + 1;
            sf_func_80076778(p, type);
            p = *(uint8_t **)(p + 0x1c);
        }
        *(int16_t *)(g + 0xc) = emitterPos1.x;
        *(int16_t *)(g + 0xe) = emitterPos1.y;
        *(int16_t *)(g + 0x10) = emitterPos1.z;
        if (life >= 0 || (*(uint32_t *)(g + 8) & 0x1000)) {
            *(int16_t *)(g + 0x18) = particleInitVel.x;
            *(int16_t *)(g + 0x1a) = particleInitVel.y;
            *(int16_t *)(g + 0x1c) = particleInitVel.z;
            if (*(uint32_t *)(g + 8) & 0x8000) {
                a = g[0x2b];
                if (a > 140)
                    a = 140;
                sh = (140 - a) >> 4;
                w.x = particleWind.x >> sh;
                w.y = 0;
                w.z = particleWind.z >> sh;
                if (!(*(uint32_t *)(g + 8) & 0x10000000))
                    EGSMathFIX_VectorClipToLength(&w, (uint32_t)(g[0x2b] * e->base / e->count) >> 1, &w);
                *(int16_t *)(g + 0x18) += w.x;
                *(int16_t *)(g + 0x1c) += w.z;
            }
            *(int16_t *)(g + 0x12) = 0;
            *(int16_t *)(g + 0x14) = 0;
            *(int16_t *)(g + 0x16) = 0;
        }
        *(int16_t *)(g + 0x28) = life;
        *(int32_t *)(g + 4) = 0;
        *(int8_t *)(g + 0x2e) = -8;
    }
    particleInitFlag = saved;
    return g;
}

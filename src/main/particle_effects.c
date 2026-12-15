/* SF3 unit: sf_func_80071c64 | sf_func_80071C64 */
#include "sf3/main_names.h"
/* sf_func_80071C64: ported from SF2 src/recovered/sf2_sweep_round7.c (sf_func_8006F870, 996 bytes; SF2 main 7e9def8)
 * onto its normalized-shape SF3 twin. SF3 moves the character-info fields +0x18 (0xE0 -> 0xF8, 0x204 -> 0x21C).
 * The routine is not in the January SYPHON.MAP, so it keeps an address name. */
#include "sf2/recovered.h"
#undef BFT

/* sf_func_80071C64: bullet-impact particle burst. Emits the hit spray along the surface normal, then a blood or secondary spray depending on whether the hit gobj is an NPC or a player. */
void *ParticleHitGobj(int32_t owner, int32_t gidx, int32_t *pos, uint32_t *dir) {
    #define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    typedef struct {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfVec;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterPoint(SfVec *);
    extern void ParticleInitLifeColorFade(int32_t, int32_t);
    extern void ParticleInitDirection(SfVec *, int32_t, int32_t);
    extern uint8_t *ParticleStart(int32_t, int32_t, int32_t);
    extern uint8_t **gobjArr[] __asm__("gGobjArray");
    extern uint8_t mpFlag[] __asm__("gMultiPlayerFlag");
    SfVec norm;
    SfVec pt;
    SfVec fwd;
    uint8_t *gobj;
    uint8_t *p;
    uint8_t *q;
    int32_t flags;
    int32_t sort;
    int32_t bit;

    sort = -0x10;
    flags = 0;
    gobj = 0;
    if (gidx >= 0) {
        gobj = gobjArr[0][gidx];
        if ((gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
            && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21C) != 0) {
            return 0;
        }
        sort = (int16_t)EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8));
    }
    GTEMath_VectorNormal(dir, (uint32_t *)&norm);
    pt.vx = pos[0] + (norm.vx >> 10);
    pt.vy = pos[1] + (norm.vy >> 10);
    pt.vz = pos[2] + (norm.vz >> 10);
    ParticleInitEmitterPoint(&pt);
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(0xF, 0xC8);
    if (gobj != 0 && (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])) {
        int16_t *m = (int16_t *)***(uint8_t ****)(*(uint8_t **)(gobj + 0x20) + 0xF8);
        fwd.vx = m[2];
        fwd.vy = m[5];
        fwd.vz = m[8];
        flags = 8;
        fwd.vy = -fwd.vy;
        if (norm.vx * fwd.vx + norm.vz * fwd.vz > 0) {
            sort += 0x32;
        } else {
            sort -= 0x14;
        }
    }
    ParticleInitDirection(&norm, 0x1FFF, 1);
    if (gobj != 0) {
        particleInitFlag = flags | 0x20830;
    } else {
        particleInitFlag = flags | 0x830;
    }
    p = ParticleStart(0x14, 7, 1);
    if (p != 0) {
        *(int16_t *)(p + 0x24) = -0x400;
        *(int16_t *)(p + 0x1E) = gidx;
        *(int8_t *)(p + 0x2E) = sort;
        if ((owner < 0 && !mpFlag[0]) || gobj == 0) {
            return p;
        }
        if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
            uint8_t *a = *(uint8_t **)(gobj + 0x18);
            int32_t hp = *(int16_t *)(a + 8);
            int32_t lim = *(int16_t *)(a + 0xC);
            if (hp <= 0) {
                return p;
            }
            if (lim < 0x33 && lim < hp) {
                return p;
            }
            if (*(uint8_t **)(gobj + 0xC) == 0) {
                return p;
            }
            ParticleInitLifeColorFade(0xF, 0xC8);
            particleInitFlag = 0x20910;
            ParticleInitDirection(&norm, 0x7FFF, 0);
            q = ParticleStart(8, 7, 1);
            if (q != 0) {
                *(int8_t *)(q + 0x2E) = sort;
                *(int16_t *)(q + 0x24) = -0x148B;
                *(int16_t *)(q + 0x1E) = gidx;
                *(uint16_t *)(q + 0x26) = *(uint16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106);
            }
        } else {
            *(int8_t *)(p + 0x2E) = sort;
            bit = 1;
            if (BFT(*(uint8_t **)(gobj + 0x10), bit)) {
                ParticleInitEmitterPoint(&pt);
                ParticleInitAngle(0x555, 0, 0xFF);
                ParticleInitLifeColorFade(0xF, 0x80);
                particleInitFlag = 0x40428;
                ParticleInitDirection(&norm, 0x1FF, 0);
                particleInitRadius = 6;
                q = ParticleStart(6, 7, 2);
                if (q != 0) {
                    *(int8_t *)(q + 0x2E) = sort;
                    *(int16_t *)(q + 0x24) = -0x10;
                    *(int16_t *)(q + 0x1E) = gidx;
                }
            }
        }
    }
    return p;
}
#undef BFT

/* SF3 unit: particle_hit_flak_jacket | ParticleHitFlakJacket */
/* SF3 MAIN 0x80072048: hand-ported from SF2 src/recovered/sf2_sweep_round7.c (sf_func_8006F870, the ParticleHitGobj-like sibling; partial shape ratio 0.78) and refined against SF3 retail.
 * Hand port: SF3's body is the flak-jacket variant (prototype ParticleHitFlakJacket), not the SF2 retail routine itself (shape ratio 0.78): sort starts at 0 and is taken only for a gobj, the player test runs for any gidx, no multiplayer/NPC blood branch, colours 8/0x406080 and 5/0x808080, flags 0x820/0x420 families, direction mode 2, count 8, particle fields +0x2C=3/+0x24=0x40, the player matrix pointer at +0xF8 (SF2 +0xE0) and the armour word at +0x21C (SF2 +0x204). One documented register hint keeps the hit gobj in s0. */
#include "sf2/recovered.h"

void *ParticleHitFlakJacket(int32_t owner, int32_t gidx, int32_t *pos, uint32_t *dir) {
    #define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    typedef struct {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfVec;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterPoint(SfVec *);
    extern void ParticleInitLifeColorFade(int32_t, int32_t);
    extern void ParticleInitDirection(SfVec *, int32_t, int32_t);
    extern uint8_t *ParticleStart(int32_t, int32_t, int32_t);
    extern uint8_t **gobjArr[] __asm__("gGobjArray");
    SfVec pt;
    SfVec norm;
    SfVec fwd;
    /* Register hint (SF1-derived technique): retail keeps the hit gobj in s0. */
    register uint8_t *gobj __asm__("$16");
    uint8_t *p;
    uint8_t *q;
    int32_t flags;
    int32_t sort;
    int32_t bit;

    sort = 0;
    flags = 0;
    gobj = 0;
    if (gidx >= 0) {
        gobj = gobjArr[0][gidx];
    }
    if ((gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
        && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21C) != 0) {
        return 0;
    }
    GTEMath_VectorNormal(dir, (uint32_t *)&norm);
    pt.vx = pos[0] + (norm.vx >> 10);
    pt.vy = pos[1] + (norm.vy >> 10);
    pt.vz = pos[2] + (norm.vz >> 10);
    ParticleInitEmitterPoint(&pt);
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(8, 0x406080);
    if (gobj != 0) {
        sort = (int16_t)EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8));
    }
    if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0]) {
        int16_t *m = (int16_t *)***(uint8_t ****)(*(uint8_t **)(gobj + 0x20) + 0xF8);
        fwd.vx = m[2];
        fwd.vy = m[5];
        fwd.vz = m[8];
        flags = 8;
        fwd.vy = -fwd.vy;
        if (norm.vx * fwd.vx + norm.vz * fwd.vz > 0) {
            sort += 0x32;
        } else {
            sort -= 0x14;
        }
    }
    if (gobj != 0) {
        particleInitFlag = flags | 0x20820;
    } else {
        particleInitFlag = flags | 0x820;
    }
    ParticleInitDirection(&norm, 0x1FFF, 2);
    p = ParticleStart(8, 7, 1);
    if (p != 0) {
        *(int8_t *)(p + 0x2C) = 3;
        *(int16_t *)(p + 0x1E) = gidx;
        *(int8_t *)(p + 0x2E) = sort;
        *(int16_t *)(p + 0x24) = 0x40;
        if (owner < 0) {
            return p;
        }
        bit = 1;
        if (BFT(*(uint8_t **)(gobj + 0x10), bit)) {
            ParticleInitEmitterPoint(&pt);
            ParticleInitAngle(0x555, 0, 0xFF);
            ParticleInitLifeColorFade(5, 0x808080);
            if (gobj != 0) {
                particleInitFlag = flags | 0x40420;
            } else {
                particleInitFlag = flags | 0x420;
            }
            ParticleInitDirection(&norm, 0x1FF, 0);
            particleInitRadius = 6;
            q = ParticleStart(6, 7, 2);
            if (q != 0) {
                *(int8_t *)(q + 0x2E) = sort;
                *(int16_t *)(q + 0x24) = 0x10;
                *(int16_t *)(q + 0x1E) = gidx;
            }
        }
    }
    return p;
}
#undef BFT

/* SF3 unit: particle_init_effect_texture | ParticleInitEffectTexture */
#include "sf3/main_names.h"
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
    extern void ParticleSetSpriteTexture(uint8_t *p, int32_t type);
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
            ParticleSetSpriteTexture(p, type);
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

/* SF3 unit: particle_wind | ParticleWind */
#include "sf3/recovered.h"

/* Adapted from the MIT SF2 team's sf2_particle_wind.c and Claude's SF3 draft.
 * FORCED: register bindings, empty keep-live and memory constraints, table
 * aliases, padded volatile work vector and ordered volatile stores. */
void ParticleWind(void)
{
    extern int16_t phaseY0, phaseY1, phase1, phase3, phase5, phase7;
    extern uint16_t phase0, phase2, phase4, phase6;
    struct {
        volatile int32_t x, y, z;
        uint8_t reserved[124];
    } work;
    register int32_t y0 __asm__("$16") = phaseY0;
    register int32_t y1 __asm__("$15") = phaseY1;
    register uint32_t wave0 __asm__("$13") = phase0;
    register int32_t wave1 __asm__("$14") = phase1;
    register uint32_t wave2 __asm__("$11"), wave4 __asm__("$8"), wave6 __asm__("$4");
    register int32_t wave3 __asm__("$12"), wave5 __asm__("$10"), wave7 __asm__("$9");
    register int32_t sinDirection __asm__("$7");
    register int32_t cosDirection __asm__("$24");
    register int32_t x __asm__("$5"), z __asm__("$6");
    register int32_t firstStrength __asm__("$3");
    register int32_t middleStrength __asm__("$2");
    register int32_t lastStrength __asm__("$3");
    register int32_t firstDeltaZ __asm__("$4"), firstDeltaX __asm__("$2");
    register int32_t middleDeltaX __asm__("$4"), middleDeltaZ __asm__("$3");
    register int32_t lastDeltaX __asm__("$2"), lastDeltaZ __asm__("$3");
    register int32_t firstCosine __asm__("$24"), height0 __asm__("$3");
    register int32_t firstSine __asm__("$2"), height1 __asm__("$2");
    register int32_t sine __asm__("$3"), cosine __asm__("$2");
    register uint32_t cosineIndex __asm__("$4"), lastIndex __asm__("$3");
    register int32_t xStep __asm__("$2"), zStep __asm__("$2");
    register int32_t finalSine __asm__("$2"), finalCosine __asm__("$3");
    register uint32_t index __asm__("$2");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define TABLE_INDEX(phase) (((phase) >> 6) & 62)
    extern int16_t cosTable[], windCos512, windSin512;
    extern int32_t particleWind[];
#define TABLE_LOAD(result, index) do { result = *(int16_t *)((uint8_t *)cosTable + (index)); BIND1(result); } while (0)
#define LOOKUP(result, phase) TABLE_LOAD(result, TABLE_INDEX(phase))
#define STORE_WIND(offset, value) particleWind[(offset)/4] = value
    BIND2(y0, y1);
    BIND2(wave0, wave1);
    sinDirection = windCos512;
    LOOKUP(height0, y0 + 1024);
    BIND1(height0);
    index = TABLE_INDEX(y1 + 1024);
    BIND1(index);
    sinDirection = -sinDirection;
    BIND1(sinDirection);
    TABLE_LOAD(height1, index);
    height0 = (-height0 >> 3) + (-height1 >> 3);
    index = TABLE_INDEX(wave0);
    BIND2(height0, index);
    work.y = height0;
    TABLE_LOAD(firstCosine, index);
    LOOKUP(firstSine, wave1 + 1024);
    firstStrength = firstCosine + 16384;
    BIND2(firstStrength, firstSine);
    firstStrength -= firstSine;
    BIND1(firstStrength);
    firstStrength >>= 6;
    BIND1(firstStrength);
    firstDeltaZ = firstStrength * sinDirection;
    __asm__ volatile ("" : "=r"(firstDeltaZ) : "0"(firstDeltaZ) : "memory");
    cosDirection = windSin512;
    BIND1(cosDirection);
    BIND1(cosDirection);
    firstDeltaX = firstStrength * cosDirection;
    wave2 = phase2;
    wave3 = phase3;
    BIND2(wave2, wave3);
    z = firstDeltaZ >> 13;
    cosineIndex = TABLE_INDEX(wave2);
    BIND2(z, cosineIndex);
    work.z = z;
    x = firstDeltaX >> 13;
    BIND1(x);
    index = TABLE_INDEX(wave3 + 1024);
    BIND2(index, x);
    work.x = x;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave4 = phase4;
    wave5 = phase5;
    BIND2(wave4, wave5);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    x -= xStep;
    cosineIndex = TABLE_INDEX(wave4);
    BIND2(x, cosineIndex);
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z += zStep;
    BIND1(z);
    index = TABLE_INDEX(wave5 + 1024);
    BIND2(index, z);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave7 = phase7;
    BIND1(wave7);
    y0 += 50;
    y1 += 75;
    BIND2(y0, y1);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    wave6 = phase6;
    BIND2(wave6, wave7);
    x += xStep;
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    lastIndex = TABLE_INDEX(wave6);
    BIND1(lastIndex);
    index = TABLE_INDEX(wave7 + 1024);
    BIND2(index, lastIndex);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(finalSine, index);
    TABLE_LOAD(finalCosine, lastIndex);
    finalSine -= 16384;
    BIND2(finalSine, finalCosine);
    lastStrength = finalCosine - finalSine;
    BIND1(lastStrength);
    lastStrength >>= 6;
    BIND1(lastStrength);

    /* Keep the C product in LO before the phase stores without emitting assembly. */
    lastDeltaX = lastStrength * cosDirection;
    __asm__("" : "=r"(y0), "=r"(y1) : "0"(y0), "1"(y1), "l"(lastDeltaX));
    *(volatile int16_t *)&phaseY0 = y0;
    *(volatile int16_t *)&phaseY1 = y1;

    BIND2(wave0, y1);
    wave0 += 3;
    wave1 += 4;

    *(volatile uint16_t *)&phase0 = wave0;

    BIND2(wave2, wave0);
    wave2 += 36;
    wave3 += 48;
    wave4 += 48;
    wave5 += 60;
    wave6 += 20;
    wave7 += 28;

    *(volatile int16_t *)&phase1 = wave1;
    *(volatile uint16_t *)&phase2 = wave2;

    *(volatile int16_t *)&phase3 = wave3;
    *(volatile uint16_t *)&phase4 = wave4;
    *(volatile int16_t *)&phase5 = wave5;

    x -= lastDeltaX >> 14;
    work.x = x;
    work.y = 0;
    STORE_WIND(0, x);
    *(volatile int32_t *)&particleWind[1] = 0;
    *(volatile uint16_t *)&phase6 = wave6;
    *(volatile int16_t *)&phase7 = wave7;
    lastDeltaZ = lastStrength * sinDirection;
    zStep = lastDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    work.z = z;
    STORE_WIND(8, z);
#undef STORE_WIND
#undef LOOKUP
#undef TABLE_LOAD
#undef TABLE_INDEX
#undef BIND2
#undef BIND1
}

/* SF3 unit: particle_explosion | ParticleExplosion */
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

/* SF3 unit: particle_smoke | ParticleSmoke */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_smoke.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleSmoke(int a, int b, int unused, int d)
{
    extern void ParticleFire(int, int, int, int, int, int, int);
    ParticleFire(a, b, d, -1, 0, 0, 8);
}

/* SF3 unit: particle_fire | ParticleFire */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_fire.c; names from the SF2 SYPHON.MAP. */

char *ParticleFire(int unused, int *position, int color, int infra, int r, int g, int b)
{
    struct v4 { int v[4]; };
    extern struct v4 sf_particle_fire_direction_8010a820;
    extern void ParticleInitDirection(int *, int, int);
    extern char *ParticleInitEffectTexture(int, int, int);
    extern void ParticleInitEmitterPoint(int *);
    extern int particleInitFlag;
    struct v4 dir = sf_particle_fire_direction_8010a820;
    char *p;

    if (infra < 0) {
        ParticleInitLifeColorNoInfrared(16, 0x808080);
    } else {
        ParticleInitLifeColorNoInfrared(16, infra);
    }
    ParticleInitEmitterPoint(position);
    dir.v[1] = color >> 8;
    ParticleInitDirection(dir.v, 0, 0);
    particleInitFlag = 0;
    p = ParticleInitEffectTexture(5, color, 0);
    if (p) {
        if (r >= 255) {
            r = 254;
        }
        if (g >= 255) {
            g = 254;
        }
        if (b >= 255) {
            b = 254;
        }
        *(uint32_t *)(p + 4) = 0x80000000 | ((r & 0xff) << 16) | ((g & 0xff) << 8) | (b & 0xff);
    }
    return p;
}


/* SF3 unit: particle_find_group | ParticleFindGroup */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_find_group.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

char *ParticleFindGroup(int id)
{
    extern short numGroups;
    extern char *particleGroupPool;
    char *found = 0;
    int i;
    short count = numGroups;
    for (i = 0; i < count; i++) {
        char *group = particleGroupPool + i * 60;
        if (*(int *)group && *(short *)(group + 0x28) == id) {
            found = group;
            break;
        }
    }
    return found;
}

/* SF3 unit: particle_fire_get_radius | ParticleFireGetRadius */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_fire_get_radius.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int ParticleFireGetRadius(short id)
{
    extern unsigned char *ParticleFindGroup(int);
    int radius = 0;
    unsigned char *group = ParticleFindGroup(id);
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff || group[0x32] == 2)
            radius = group[0x2b] * 2;
    }
    return radius;
}

/* SF3 unit: particle_fire_show | ParticleFireShow */
#include "sf3/recovered.h"

/* ParticleFireShow 0x80072DF4 (924 bytes): fresh C from the SF3 disassembly (copilot round 10), after the
 * SF2 ParticleFire port. Emits a fire particle at a position for an object: random grey life color,
 * blue tint and half size for objects linked to a type 0x43 object, size scaled by the object's
 * +0x4A scale, and direction along the object's path segment for kind 16/5 objects (otherwise a
 * random upward drift, downward for type 12). Keys: built with -G8 (particleInitFlag is gp-relative);
 * the other globals are unsized array aliases so retail's lui addressing is kept. */

typedef struct SfPfVec { int32_t x, y, z, w; } SfPfVec;
typedef struct SfPfPath { uint8_t pad_0[4]; int16_t *points; } SfPfPath;
typedef struct SfPfGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[34]; uint8_t kind; } SfPfGobj;
typedef struct SfPfInfo { uint8_t pad_0[42]; uint8_t type; uint8_t pad_2b[5]; int32_t link; uint8_t pad_34[22]; int16_t scale; } SfPfInfo;

extern SfPfInfo *sfPfInfo[] __asm__("gameObjectsInfo");
extern SfPfGobj **sfPfGobjs[] __asm__("gGobjArray");
extern int32_t sfPfCount[] __asm__("gLevelGameObjCount");
extern int16_t sfPfTaser[] __asm__("gTaserGobjID");
extern int32_t particleInitFlag;
extern SfPfVec sf_particle_fire_direction_8010a820;
extern int rand(void);
extern void ParticleInitEmitterPoint(int32_t *position);
extern int32_t sf3_level_get_path_info_role(int16_t id, int32_t *length, SfPfPath **path);
extern int32_t particleMakeMask(int32_t size);
extern void ParticleInitDirection(SfPfVec *dir, int32_t a, int32_t b);
extern void ParticleInitEffectTexture(int32_t type, int32_t size, int32_t life);

void ParticleFireShow(int16_t id, int32_t *position, int32_t size, int32_t type)
{
    SfPfVec dir;
    SfPfVec a;
    SfPfVec b;
    int32_t length;
    SfPfPath *path = 0;
    int32_t flags = 0;
    int32_t c;
    int32_t m;
    int32_t scale;
    SfPfGobj *gobj;
    SfPfGobj *link;

    dir = sf_particle_fire_direction_8010a820;
    c = (rand() & 0x7F) + 0x40;
    ParticleInitLifeColorNoInfrared(16, ((c << 16) + (c << 8)) | c);
    ParticleInitEmitterPoint(position);
    if (id > 0) {
        if (id < sfPfCount[0]) {
            gobj = sfPfGobjs[0][id];
            scale = sfPfInfo[0][id].scale;
            if (sfPfInfo[0][gobj->id].link >= 0) {
                link = sfPfGobjs[0][sfPfInfo[0][gobj->id].link];
                if (link != 0 && sfPfInfo[0][link->id].type == 0x43) {
                    ParticleInitLifeColorNoInfrared(16, 0x404080);
                    type = 10;
                    size >>= 1;
                }
            }
            if (type != 2 && scale != 0)
                size = (scale * size) >> 3;
            if ((gobj->kind == 16 || gobj->kind == 5) && sfPfInfo[0][gobj->id].type != 0xD) {
                sf3_level_get_path_info_role(id, &length, &path);
                if (path != 0) {
                    if (length == 0)
                        length = size >> 5;
                    a.x = path->points[0];
                    a.y = path->points[1];
                    a.z = path->points[2];
                    b.x = path->points[4];
                    b.y = path->points[5];
                    b.z = path->points[6];
                    dir.x = b.x - a.x;
                    dir.y = b.y - a.y;
                    dir.z = b.z - a.z;
                    GTEMath_VectorNormal((const uint32_t *)&dir, (uint32_t *)&dir);
                    dir.x = (length * dir.x) >> 12;
                    dir.y = (length * dir.y) >> 12;
                    dir.z = (length * dir.z) >> 12;
                }
            }
        } else if ((id & 0x7FF) == sfPfTaser[0]) {
            flags = 0x200000;
        }
        flags |= 0x2000000;
    }
    if (path == 0) {
        m = (size + (particleMakeMask(size) & rand())) >> 7;
        dir.y = m;
        if (type == 12)
            dir.y = -m * 4;
    }
    ParticleInitDirection(&dir, 0, 0);
    particleInitFlag = flags;
    ParticleInitEffectTexture(type, size, id);
}

/* SF3 unit: particle_fire_move | ParticleFireMove */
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


/* SF3 unit: particle_fire_hide | ParticleFireHide */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_fire_hide.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleFireHide(short id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup(id);
    if (group)
        ParticleGroupFree(group);
}

/* SF3 unit: particle_fire_set_time | ParticleFireSetTime */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern uint8_t *ParticleFindGroup(short id);

void ParticleFireSetTime(short id, int red, int green, int blue)
{
    uint8_t *group = ParticleFindGroup(id);
    if (group) {
        *(uint32_t *)(group + 4) = 0x80000000 | ((red & 0xff) << 16) | ((green & 0xff) << 8) | (blue & 0xff);
        if (red == 0 && green != 0)
            group[50] = 2;
    }
}
/* SF3 unit: particle_fire_fade | ParticleFireFade */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP (rand is the PsyQ libc call). */
extern int rand(void);
extern void ParticleFireSetTime(short id, int start, int fade, int end);

void ParticleFireFade(short id)
{
    int fade = (rand() & 15) + 10;
    ParticleFireSetTime(id, 0, fade, (rand() & 31) + 10);
}
/* SF3 unit: particle_is_npc_on_fire | ParticleIsNPCOnFire */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_is_npcon_fire.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int ParticleIsNPCOnFire(int id)
{
    extern unsigned char *ParticleFindGroup(int);
    int result = 0;
    unsigned char *group = ParticleFindGroup((short)(id | 0x4000));
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff)
            result = 1;
    }
    return result;
}

/* SF3 unit: particle_npc_fire_show | ParticleNPCFireShow */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_npcfire_show.c; names from the SF2 SYPHON.MAP. */

void ParticleNPCFireShow(unsigned short id, int a, int b)
{
    extern short gTaserGobjID;
    extern uint8_t *ParticleFireShow(short, int, int, int);
    extern int rand(void);
    uint8_t *p;
    uint8_t *gobj;
    int mode = 2;
    if ((id & 0xfff) == gTaserGobjID)
        mode = 0;
    else
        b <<= 2;
    p = ParticleFireShow(id | 0x4000, a, b, mode);
    if (p) {
        gobj = (uint8_t *)gGobjArray[id & 0xfff];
        *(int *)(p + 4) = mode == 0 ? 0x800000ff : 0x8000ff00;
        p[47] = rand() & 15;
        if (*(uint8_t **)(gobj + 8))
            p[46] = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8)) - 30;
        *(short *)(p + 30) = *(short *)(gobj + 2);
    }
}

/* SF3 unit: particle_npc_fire_hide | ParticleNPCFireHide */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_npcfire_hide.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleNPCFireHide(int id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup((short)(id | 0x4000));
    if (group)
        ParticleGroupFree(group);
}

/* SF3 unit: particle_npc_fire_fade | ParticleNPCFireFade */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_npcfire_fade.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

void ParticleNPCFireFade(int id)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern uint8_t *ParticleFindGroup(short);
    extern int rand(void);
    uint8_t *g = ParticleFindGroup(id | 0x4000);
    int c;
    int green;
    c = *(int *)(g + 4) & 0xffffff;
    if (!g || c < 0 || !(c & 0x808080))
        return;
    if ((short)id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && (short)id == *(short *)(gPlayerInfo[1].gobj + 2))) {
        *(int *)(g + 4) = 0x8000001f;
        return;
    }
    green = 0;
    if ((c & 0xff00) && !(c & 0xff0000)) {
        g[50] = 2;
        green = ((rand() & 0x3f) + 20) << 8;
    }
    *(int *)(g + 4) = (green | ((rand() & 0x3f) + 30)) | 0x80000000;
}

/* SF3 unit: particle_npcfire_move | ParticleNPCFireMove */
#include "sf3/recovered.h"

int32_t ParticleNPCFireMove(int32_t id, int32_t *pos)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFireVector;
    extern uint8_t *ParticleFindGroup(int16_t id);
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *fireLightGroup;
    extern SfFireVector fireLightPos;
    int32_t result = 0;
    uint8_t *group = ParticleFindGroup(id | 0x4000);

    if (group != 0) {
        uint8_t *gobj = gGobjArrayFar[0][id & 0xfff];
        uint8_t *frame;
        if (group == fireLightGroup)
            fireLightPos = *(SfFireVector *)pos;
        if (*(void **)(gobj + 8) != 0)
            group[46] = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8)) + 15;
        *(uint32_t *)(group + 8) |= 0x4000000;
        frame = *(uint8_t **)(gobj + 12);
        *(int16_t *)(group + 18) = *(int32_t *)(frame + 16) >> 13;
        *(int16_t *)(group + 20) = *(int32_t *)(frame + 20) >> 13;
        *(int16_t *)(group + 22) = *(int32_t *)(frame + 24) >> 13;
        *(int16_t *)(group + 12) = pos[0];
        *(int16_t *)(group + 14) = pos[1];
        *(int16_t *)(group + 16) = pos[2];
        group[43] -= group[43] >> 4;
        *(int16_t *)(group + 26) = group[43] >> 1;
    } else {
        result = 1;
    }
    return result;
}
/* SF3 unit: particle_tear_gas_launcher | ParticleTearGasLauncher */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_tear_gas_launcher.c; names from the SF2 SYPHON.MAP. */

struct SfGlPart;

void ParticleTearGasLauncher(int id, int32_t *point)
{
    extern struct SfGlPart *ParticleGrenadeLauncher(int, int32_t *);
    short *particle = (short *)ParticleGrenadeLauncher(id, point);
    if (particle) {
        particle[0x14] = 0;
        particle[0x0f] = id * 16 + (*(uint32_t *)&gExeTick & 15);
    }
}

/* SF3 unit: particle_grenade_launcher | ParticleGrenadeLauncher */
#include "sf3/main_names.h"
#include <stdint.h>

typedef struct SfGlInfo { uint8_t pad_0[42]; uint8_t type; uint8_t pad_2b[31]; int16_t kind; uint8_t pad_4c[0]; } SfGlInfo;
typedef struct SfGlFrame { uint8_t pad_0[4]; int16_t rx; uint8_t pad_6[4]; int16_t ry; uint8_t pad_c[4]; int16_t rz; uint8_t pad_12[2]; int32_t x, y, z; } SfGlFrame;
typedef struct SfGlNode { uint8_t pad_0[12]; SfGlFrame *frame; } SfGlNode;
typedef struct SfGlGobj { uint8_t pad_0[8]; SfGlNode *node; } SfGlGobj;
typedef struct SfGlData { int32_t pos[4]; int32_t dir[3]; int16_t h1c, h1e, h20, h22, h24, h26, h28, h2a; } SfGlData;

typedef struct SfGlPart {
    struct SfGlData *data;
    uint8_t pad_4[4];
    int32_t flags;
    int16_t tx, ty, tz;
    uint8_t pad_12[14];
    int16_t h20, id, h24, pad_26;
    int16_t h28;
    uint8_t pad_2a[5];
    uint8_t steps;
    uint8_t pad_30[4];
    int32_t w34, w38;
    uint8_t pad_3c[16];
} SfGlPart;

extern SfGlInfo *gameObjectsInfo;
extern SfGlGobj **gGobjArray;
extern int16_t menuId_14D4 __asm__("gSysInfo");
extern int16_t ssBarrelId;
extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size);
extern int32_t WeaponGetTip(SfGlGobj *gobj, int32_t *tip);
extern void GTEMath_VectorNormal(int32_t *in, int32_t *out);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);

SfGlPart *ParticleGrenadeLauncher(int32_t id, int32_t *target)
{
    int32_t dir[4];
    int32_t tip[4];
    int32_t rot[4];
    int32_t dist;
    int32_t shift;
    int32_t steps;
    int32_t dshift;
    SfGlPart *particle;
    SfGlData *data;
    SfGlGobj *g;

    dshift = 5;
    if (gameObjectsInfo[id].type == 0x18) {
        SfGlFrame *f =  gGobjArray[id]->node->frame;
        tip[0] = f->x;
        tip[1] = f->y;
        tip[2] = f->z;
        tip[1] = -tip[1];
        dshift = 1;
        shift = 5;
    } else {
        WeaponGetTip(gGobjArray[id], tip);
        shift = 7;
        if (menuId_14D4 == 11 && gameObjectsInfo[id].kind == 0x42) {
            SfGlFrame *f;
            g = gGobjArray[ssBarrelId];
            f = g->node->frame;
            tip[0] = f->x;
            tip[1] = f->y;
            tip[2] = f->z;
            tip[1] = -tip[1];
            f = g->node->frame;
            rot[0] = f->rx;
            rot[1] = f->ry;
            rot[2] = f->rz;
            rot[1] = -rot[1];
            dshift = 8;
            tip[0] += (rot[0] * 139) >> 10;
            tip[1] += (rot[1] * 139) >> 10;
            tip[2] += (rot[2] * 139) >> 10;
        }
    }
    dir[0] = target[0] - tip[0];
    dir[1] = target[1] - tip[1];
    dir[2] = target[2] - tip[2];
    GTEMath_VectorNormal(dir, dir);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, target, &dist);
    steps = dist / (0x1000 >> (12 - shift));
    if (steps <= 0)
        steps = 1;
    dir[0] <<= shift;
    dir[1] <<= shift;
    dir[2] <<= shift;
    particle = (SfGlPart *)ParticlePoolAllocate(1, 0, 76);
    if (particle != 0) {
        register int32_t numerator __asm__("$6");
        register int32_t quotient __asm__("$6");
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        particle->flags = 0x2000000;
        particle->tx = target[0];
        y = target[1];
        __asm__ volatile ("" : "=r"(y) : "0"(y) : "$6");
        numerator = 2048;
        __asm__ ("" : "=r"(numerator) : "0"(numerator));
        particle->ty = y;
        z = target[2];
        __asm__ ("" : "=r"(z) : "0"(z));
        particle->h20 = -1;
        __asm__ volatile ("" : "=r"(steps), "=r"(numerator) : "0"(steps), "1"(numerator) : "memory");
        quotient = numerator / steps;
        __asm__ volatile ("" : "=r"(quotient) : "0"(quotient) : "memory");
        particle->w34 = 6;
        particle->w38 = 5;
        particle->id = id;
        particle->steps = steps;
        particle->h28 = 2;
        particle->tz = z;
        data = particle->data;
        data->pos[0] = tip[0] << 12;
        data->pos[1] = tip[1] << 12;
        data->pos[2] = tip[2] << 12;
        data->dir[0] = dir[0];
        data->dir[1] = dir[1];
        data->dir[2] = dir[2];
        data->h26 = 1;
        particle->h24 = dist >> dshift;
        data->h24 = 0;
        data->h2a = quotient;
    }
    return particle;
}

/* SF3 unit: particle_update_grenade_launcher | ParticleUpdateGrenadeLauncher */
#include "sf3/recovered.h"

void ParticleUpdateGrenadeLauncher(uint8_t *particle)
{
    extern int rsin(int a);
    extern int rand(void);
    extern void ParticleHitWall(int id, int32_t *pos, int32_t *dir, int color);
    extern int32_t mPointSrcLights[];
    extern int16_t gSysInfo[];
    extern void EGSDisplayPointSourceOn_l(int32_t *light) __asm__("EGSDisplayPointSourceOn");
    extern void EGSDisplayPointSourceParams_l(int32_t *light, int radius, int color) __asm__("EGSDisplayPointSourceParams");
    extern void EGSFrameSetPosition_l(void *frame, int mode, int32_t *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitDirectionZero(void);
    extern int32_t particleInitFlag;
    extern void ParticleInitLifeColorNoInfrared_l(int life, int color) __asm__("ParticleInitLifeColorNoInfrared");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitEffectTexture(int type, int color, int flags);
    int32_t *data = *(int32_t **)particle;
    int32_t pos[4];
    int s;

    data[0] += data[4];
    data[1] += data[5];
    data[2] += data[6];
    s = *(int16_t *)(particle + 36) * rsin(*(int16_t *)((uint8_t *)data + 36));
    *(int16_t *)((uint8_t *)data + 36) += *(int16_t *)((uint8_t *)data + 42);
    pos[0] = data[0] >> 12;
    pos[1] = (data[1] + s) >> 12;
    pos[2] = data[2] >> 12;
    if (*(int16_t *)(particle + 40) != 0) {
        int color = (((rand() & 0x7f) + 32) << 8) + 255;
        ParticleHitWall(-1, pos, data + 4, color);
        if (mPointSrcLights[1] == 0) {
            if (gSysInfo[0] != 11)
                EGSDisplayPointSourceOn_l(&mPointSrcLights[1]);
            mPointSrcLights[0] = 0;
        }
        EGSDisplayPointSourceParams_l(&mPointSrcLights[1], 100, color);
        EGSFrameSetPosition_l(*(void **)&mPointSrcLights[12], 0, pos);
    } else {
        ParticleInitDirectionZero();
        particleInitFlag = 0;
        ParticleInitLifeColorNoInfrared_l(16, 0x808080);
        ParticleInitEmitterPoint(pos);
        ParticleInitEffectTexture(14, 204, -1);
    }
}

/* SF3 unit: particle_fire_wave_death | ParticleFireWaveDeath */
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

/* SF3 unit: particle_hit_wall | ParticleHitWall */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_hit_wall.c; names from the SF2 SYPHON.MAP. */

char *ParticleHitWall(int id, int *position, int *normal, int color)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0"); /* retail reaches gGobjArray with lui here */
    extern int particleInitFlag;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitNegativeDirection(int *, int, int);
    extern char *ParticleStart(int, int, int);
    int n[4];
    char *particle;
    GTEMath_VectorNormal((void *)normal, (void *)n);
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColorFade((gSystemTick[0] & 1) | 4, color);
    particleInitFlag = 32;
    ParticleInitNegativeDirection(n, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        if (id >= 0 && ((*(uint8_t **)((uint8_t *)(*gGobjArrayFar)[id] + 8))[11] & 1))
            ((signed char *)particle)[46] = -30;
        *(short *)(particle + 36) = 0;
    }
    return particle;
}

/* SF3 unit: particle_fuse | ParticleFuse */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_fuse.c; names from the SF2 SYPHON.MAP. */

void ParticleFuse(int *position)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    struct vec4 direction = sf_splash_direction_8010a810;
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    char *particle;
    int c;
    ParticleInitEmitterMask(position, &mask);
    c = (rand() & 0x3f) + 100;
    ParticleInitLifeColorFade(3, ((c << 16) + (c << 8)) | c);
    particleInitFlag = 2096;
    ParticleInitDirection(&direction, 511, 0);
    particleInitRadius = 8;
    particle = ParticleStart(4, 7, 2);
    if (particle) {
        particle[44] = 3;
        *(short *)(particle + 36) = 0;
    }
}

/* SF3 unit: particle_hit_snow | ParticleHitSnow */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_hit_snow.c; names from the SF2 SYPHON.MAP. */

char *ParticleHitSnow(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern struct vec4 sf_hit_dirt_direction_8010a840;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    struct vec4 direction = sf_hit_dirt_direction_8010a840;
    struct vec4 *m;
    char *particle;
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColor(16, color);
    particleInitFlag = 3345;
    ParticleInitDirection(&direction, 8191, 3);
    particle = ParticleStart(8, 7, 1);
    m = &mask;
    if (particle)
        *(short *)(particle + 38) = position[1] - 32;
    ParticleInitEmitterMask(position, m);
    particleInitFlag = 3120;
    ParticleInitLifeColorFade(4, color);
    particle = ParticleStart(8, 7, 1);
    if (particle)
        *(short *)(particle + 36) = 0;
    return particle;
}

/* SF3 unit: particle_hit_dirt | ParticleHitDirt */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_hit_dirt.c; names from the SF2 SYPHON.MAP. */

void ParticleHitDirt(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern struct vec4 sf_hit_dirt_direction_8010a840;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    struct vec4 direction = sf_hit_dirt_direction_8010a840;
    char *particle;
    ParticleInitEmitterMask(position, &mask);
    particleInitFlag = 3120;
    ParticleInitDirection(&direction, 16383, 2);
    ParticleInitLifeColorFade(6, color);
    particle = ParticleStart(8, 7, 1);
    if (particle)
        *(short *)(particle + 36) = 0;
}

/* SF3 unit: particle_find_floor | ParticleFindFloor */
/* ParticleFindFloor: name by position from the SF2 prototype SYPHON.MAP; gLevData2 starts with a count of floor heights (layout guess). */
#include <stdint.h>
extern int16_t *gLevData2;

int ParticleFindFloor(int y)
{
    int16_t *table = gLevData2;
    int result = y;
    int count = table[0];
    int16_t *h = table + 1;
    int i;

    for (i = 0; i < count; i++) {
        if (h[i] - 128 < y) {
            result = h[i] - 64;
            break;
        }
    }
    return result;
}



/* SF3 unit: particle_spark_shower | ParticleSparkShower */
/* SF3 MAIN 0x80074394: ported from SF2 src/recovered/sf2_sweep_round10.c (ParticleSparkShower) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 raises the burst origin on level 4 only (SF2: levels 15-17); the point-source light record is relinked to 0x80136974.
 * Renamed SF2-address labels: D_8010A850->D_8010D550, D_80133374->D_80136998, D_80133350->D_80136974. */
#include "sf2/recovered.h"

/* ParticleSparkShower: Emits a spark shower burst with a fading point-source light at the impact position. */
uint8_t *ParticleSparkShower(uint8_t *gobj, int32_t mask, int32_t color) {
    typedef struct { int32_t w[4]; } SfDir;
    typedef struct { int32_t on; uint8_t pad04[0x28]; SfFrame *frame; } SfPtSrc;
    extern SfDir D_8010D550;
    extern int16_t gSysInfo[];
    extern int16_t gTaserGobjID[];
    extern int32_t particleInitFlag;
    extern int32_t D_80136998[];
    extern int32_t mPointSrcLights[];
    extern SfPtSrc D_80136974;
    extern int32_t ParticleFindFloor();
    extern void ParticleInitEmitterMask();
    extern void ParticleInitEmitterPoint();
    extern void ParticleInitLifeColorFade();
    extern void ParticleInitDirection();
    extern uint8_t *ParticleStart();
    SfDir dir;
    int32_t n;
    int32_t floor;
    uint8_t *p;

    dir = D_8010D550;
    n = (rand() & 7) + 1;
    if (gSysInfo[0] == 4) {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4) - 320);
    } else {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4));
    }
    if (mask != 0) {
        ParticleInitEmitterMask(gobj, mask);
    } else {
        ParticleInitEmitterPoint(gobj);
    }
    ParticleInitLifeColorFade((rand() & 7) + 6, color);
    particleInitFlag = 0x850;
    ParticleInitDirection(&dir, ((rand() & 3) << 15) | 0x7FFF, 0);
    p = ParticleStart(n, 7, 1);
    if (gTaserGobjID[0] < 0) {
        EGSFrameSetPosition(D_80136974.frame, 0, (const uint32_t *)gobj);
        if (D_80136974.on == 0 || D_80136998[0] < n * 32) {
            D_80136998[0] = n * 32;
            EGSDisplayPointSourceParams((uint8_t *)&D_80136974, 500, (((n * 32) << 16) + ((n * 16) << 8)) + (n * 16));
            if (D_80136974.on == 0) {
                EGSDisplayPointSourceOn((uint32_t *)&D_80136974);
                mPointSrcLights[0] = 1;
            }
        }
    }
    if (p != 0) {
        p[0x2E] = 20;
        *(int16_t *)(p + 0x26) = floor;
    }
    return p;
}

/* SF3 unit: particle_spark_shower_time | ParticleSparkShowerTime */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_spark_shower_time.c; names from the SF2 SYPHON.MAP. */

void ParticleSparkShowerTime(int id, int a, int b, int c, int count)
{
    extern char *ParticleSparkShower(int, int, int);
    int i;
    char *p;
    for (i = 0; i < count; i++) {
        p = ParticleSparkShower(a, b, c);
        if (p) {
            p[47] = i;
            if (id >= 0 && ((*(uint8_t **)((uint8_t *)gGobjArray[id] + 8))[11] & 1))
                ((signed char *)p)[46] = -30;
        }
    }
}

/* SF3 unit: particle_spark_sphere | ParticleSparkSphere */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_spark_sphere.c; names from the SF2 SYPHON.MAP. */

char *ParticleSparkSphere(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    struct vec4 direction = sf_splash_direction_8010a810;
    char *particle;
    particleInitFlag = 0x8110;
    ParticleInitEmitterPoint(position);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(40, color);
    ParticleInitDirection(&direction, ((rand() & 3) << 15) | 0x7fff, 0);
    particleInitRadius = 8;
    particle = ParticleStart((rand() & 15) + 4, 7, 2);
    if (particle) {
        particle[44] = 3;
        *(short *)(particle + 36) = -5259;
    }
    return particle;
}

/* SF3 unit: particle_splash | ParticleSplash */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_splash.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleSplash(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern void ParticleInitLifeColorFade(int, int);
    extern int particleInitFlag;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 direction = sf_splash_direction_8010a810;
    char *particle;
    ParticleInitLifeColorFade(5, color);
    particleInitFlag = 256;
    direction.w[1] = 6144;
    ParticleInitEmitterPoint(position);
    ParticleInitDirection(&direction, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        ((signed char *)particle)[0x2e] = -10;
        *(short *)(particle + 0x26) = position[1] - 8;
    }
}


/* SF3 unit: particle_wood | ParticleWood */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_wood.c; names from the SF2 SYPHON.MAP. */

char *ParticleWood(int *position, int *normal, int color)
{
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitNegativeDirection(int *, int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    int n[4];
    char *particle;
    ParticleInitEmitterPoint(position);
    GTEMath_VectorNormal((void *)normal, (void *)n);
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColorFade(5, color);
    particleInitFlag = 0x8020;
    ParticleInitNegativeDirection(n, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        *(short *)(particle + 36) = 0;
        ParticleInitAngle(1365, 0, 255);
        ParticleInitLifeColorFade(10, color);
        ParticleInitNegativeDirection(n, ((rand() & 3) << 16) | 0xfff, 0);
        particleInitRadius = 10;
        particle = ParticleStart((rand() & 3) + 1, 7, 2);
        if (particle)
            particle[44] = 3;
    }
    return particle;
}

/* SF3 unit: particle_glass_point | ParticleGlassPoint */
#include "sf3/recovered.h"

/* ParticleGlassPoint: SYPHON.MAP name. Glass hit effect for object 'id': glass panes (class 38) get two puffs of
 * fine shards, anything else a burst of shards resting on the floor below (path floor, floor search 320 units higher
 * on levels 15-17, clamp near the level-10 water line) plus a sparkle when the object is breakable (flag 2). */
uint8_t *ParticleGlassPoint(int id, int32_t *pos)
{
    extern uint8_t *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern int16_t gSysInfo_a[] __asm__("gSysInfo");
    extern int32_t rand(void);
    extern int ParticleFindFloor_l(int y) __asm__("ParticleFindFloor");
    extern void ParticleInitEmitterPoint_l(int32_t *pos) __asm__("ParticleInitEmitterPoint");
    extern void ParticleInitAngle_l(int a, int b, int c) __asm__("ParticleInitAngle");
    extern void ParticleInitLifeColor_l(int life, int color) __asm__("ParticleInitLifeColor");
    extern void ParticleInitLifeColorFade_l(int life, int color) __asm__("ParticleInitLifeColorFade");
    extern void ParticleInitDirection_l(SfOffset4 *direction, int32_t spread, int32_t zero) __asm__("ParticleInitDirection");
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    extern void LevelGetPathInfo_l(int id, int *a, uint8_t **path) __asm__("LevelGetPathInfo");
    SfOffset4 dir = {0, 4096, 0, 0};
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *group;
    uint8_t *g2;
    uint8_t *path;
    int tmp;
    int floor;

    if (gameObjectsInfo_l[id * 76 + 42] == 38) {
        ParticleInitEmitterPoint_l(pos);
        ParticleInitAngle_l(512, 255, 255);
        ParticleInitLifeColor_l(12, 0x204080);
        particleInitFlag = 1281;
        ParticleInitDirection_l(&dir, 32767, 2);
        particleInitRadius = 4;
        group = ParticleStart(8, 7, 2);
        if (group) {
            *(int16_t *)(group + 38) = pos[1] - 16;
        }
        dir.word[1] = 8192;
        ParticleInitAngle_l(1365, 0, 255);
        ParticleInitLifeColor_l(7, 0x6080c0);
        ParticleInitDirection_l(&dir, 4095, 1);
        particleInitRadius = 5;
        group = ParticleStart(8, 7, 2);
        if (group) {
            group[44] = 3;
            *(int16_t *)(group + 38) = pos[1] - 16;
        }
    } else {
        path = 0;
        LevelGetPathInfo_l(id, &tmp, &path);
        if (path) {
            floor = *(int16_t *)(*(uint8_t **)(path + 4) + 10) + 32;
        } else if (gSysInfo_a[0] == 5) {
            floor = pos[1] - 288;
        } else if (gSysInfo_a[0] == 3) {
            floor = pos[1] - 384;
        } else if (gSysInfo_a[0] == 28 || gSysInfo_a[0] == 15) {
            floor = ParticleFindFloor_l(pos[1] - 160);
        } else {
            floor = ParticleFindFloor_l(pos[1]);
        }
        ParticleInitEmitterPoint_l(pos);
        ParticleInitAngle_l(512, 255, 255);
        ParticleInitLifeColor_l(12, 0xbf9f9f);
        particleInitFlag = 1409;
        ParticleInitDirection_l(&dir, 32767, 0);
        particleInitRadius = 8;
        group = ParticleStart(16, 7, 2);
        if (group) {
            *(int16_t *)(group + 38) = floor;
            *(int8_t *)(group + 46) = -15;
        }
        if (gobj[0] & 2) {
            ParticleInitAngle_l(1365, 0, 255);
            ParticleInitLifeColorFade_l(8, 0xffff);
            particleInitFlag = 1;
            ParticleInitDirection_l(&dir, 0xffff, 1);
            particleInitRadius = 3;
            g2 = ParticleStart((rand() & 15) + 15, 7, 2);
            if (g2) {
                *(int16_t *)(g2 + 36) = -5259;
                *(int16_t *)(g2 + 38) = floor;
            }
        }
    }
    return group;
}


/* SF3 unit: particle_glass_v_ram_setup | particleGlassVRamSetup */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_glass_vram_setup.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleGlassVRamSetup(int x, int y, int w, int h, int clutX, int clutY, int mode)
{
    extern short gtVRamW, gtVRamX, gtVRamY, gtVRamH, gtVRamTP, gtCLUT;
    gtVRamW = w;
    gtVRamX = x;
    gtVRamY = y;
    gtVRamH = h;
    gtVRamTP = GetTPage(1, mode, x, y);
    gtCLUT = (clutY << 6) | ((clutX >> 4) & 0x3f);
}

/* SF3 unit: particle_glass_texture | particleGlassTexture */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80074C74 (680 bytes). particleGlassTexture: SF2 prototype SYPHON.MAP name (opcode-shape 1.000, 680 B);
 * SF1 retail twin 0x80051E08 (680 B, opcode shape 1.000). Port of the SF1 Claude match-main round-4 form
 * (D:/Claude/SF1 claude-match-main src/recovered/claude_main_r4.c, 2026-12-06): maps three glass-pane vertices to u/v
 * inside the current glass texture (tpage, CLUT, VRAM origin and size, pane origin and extent) and stores CLUT and
 * tpage. SF3 adaptation: the ten glass-texture halfwords are packed (gtVRamTP..D_80122508, stride 2; SF1 stride 4).
 * Whole function rebuilds byte-exact. */

void particleGlassTexture(uint8_t *polyPtr, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    typedef struct SfGtUV {
        uint8_t u;
        uint8_t v;
        uint16_t attr;
    } SfGtUV;
    typedef struct SfGtPoly {
        uint8_t pad00[20];
        SfGtUV uv0;
        uint8_t pad18[4];
        SfGtUV uv1;
        uint8_t pad20[4];
        SfGtUV uv2;
    } SfGtPoly;
    extern int16_t gtVRamTP;
    extern int16_t gtCLUT;
    extern int16_t gtVRamX;
    extern int16_t gtVRamY;
    extern int16_t gtVRamW;
    extern int16_t gtVRamH;
    extern int16_t D_80122502;
    extern int16_t D_80122504;
    extern int16_t D_80122506;
    extern int16_t D_80122508;
#define poly ((SfGtPoly *)polyPtr)
    SfGtUV *uv;
    int32_t page;
    int32_t u;
    int32_t v;

    u = gtVRamX + (x0 - D_80122502) * gtVRamW / D_80122506;
    v = gtVRamY + gtVRamH - (y0 - D_80122504) * gtVRamH / D_80122508;
    uv = &poly->uv0;
    page = gtVRamTP & 0x1F;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtCLUT;
    u = gtVRamX + (x1 - D_80122502) * gtVRamW / D_80122506;
    v = gtVRamY + gtVRamH - (y1 - D_80122504) * gtVRamH / D_80122508;
    uv = &poly->uv1;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtVRamTP;
    u = gtVRamX + (x2 - D_80122502) * gtVRamW / D_80122506;
    v = gtVRamY + gtVRamH - (y2 - D_80122504) * gtVRamH / D_80122508;
    uv = &poly->uv2;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
#undef poly
}

/* SF3 unit: particle_build_glass | ParticleBuildGlass */
#include <stdint.h>

/* SF3 MAIN 0x80074F1C (716 bytes). ParticleBuildGlass: SF2 prototype SYPHON.MAP name. Builds one glass shard from a centre point, a half-extent and an end point.
 * Positions the shard at the weighted midpoint, derives its three corner offsets (the third one
 * scaled by a random 8..23/8 factor), mirrors X/Z for kind 6, optionally sets up the textured
 * polygon, then stores each corner's angle, length and depth. Field layout is a guess. */
typedef struct { int32_t x, y, z; } GlassVec;

extern int rand(void);
extern int32_t ratan2(int32_t y, int32_t x);
extern int32_t SquareRoot0(int32_t a);
extern void ParticleGlassSetPoly(uint8_t *poly, int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                                 int32_t x2, int32_t y2);

void ParticleBuildGlass(uint8_t *shard, GlassVec *start, GlassVec *delta, GlassVec *end, int32_t kind,
                        int32_t textured)
{
    GlassVec *pos = (GlassVec *)shard;
    int32_t midX, midY, midZ;
    int32_t cx, cy, cz;
    int32_t ax, ay, az;
    int32_t bx, by, bz;
    int32_t tx, ty, tz;
    int32_t r, tmp;

    midX = (start->x + (delta->x >> 1) + end->x) >> 1;
    midY = (start->y + (delta->y >> 1) + end->y) >> 1;
    midZ = (start->z + (delta->z >> 1) + end->z) >> 1;
    pos->x = (start->x + (delta->x >> 1) + midX) >> 1;
    cx = pos->x;
    cy = (start->y + (delta->y >> 1) + midY) >> 1;
    pos->y = cy;
    cz = (start->z + (delta->z >> 1) + midZ) >> 1;
    pos->z = cz;
    ax = start->x - cx;
    az = start->z - cz;
    bx = ax + delta->x;
    bz = az + delta->z;
    ay = start->y - cy;
    by = ay + delta->y;
    r = (rand() & 0xF) + 8;
    tx = ((midX - cx) * r) >> 3;
    tz = ((midZ - cz) * r) >> 3;
    ty = ((midY - cy) * r) >> 3;
    if (kind == 6) {
        tmp = ax; ax = az; az = tmp;
        tmp = bx; bx = bz; bz = tmp;
        tmp = tx; tx = tz; tz = tmp;
        cx = cz;
    }
    if (textured)
        particleGlassTexture(shard + 0x30, cx + ax, cy + ay, cx + bx, cy + by, cx + tx, cy + ty);
    else
        *(int16_t *)(shard + 0x36) = 3;
    *(int16_t *)(shard + 0x58) = ratan2(ay, ax);
    *(int16_t *)(shard + 0x5A) = SquareRoot0(ay * ay + ax * ax);
    *(int16_t *)(shard + 0x5C) = az;
    *(int16_t *)(shard + 0x2A) = ratan2(by, bx);
    *(int16_t *)(shard + 0x5E) = SquareRoot0(by * by + bx * bx);
    *(int16_t *)(shard + 0x60) = bz;
    *(int16_t *)(shard + 0x2C) = ratan2(ty, tx);
    *(int16_t *)(shard + 0x62) = SquareRoot0(ty * ty + tx * tx);
    *(int16_t *)(shard + 0x64) = tz;
    *(int16_t *)(shard + 0x24) = 0;
}

/* SF3 unit: particle_make_mask | particleMakeMask */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_make_mask.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned int particleMakeMask(int value)
{
    extern int Lzc(int);
    unsigned int mask = 0;
    if (value != 0) {
        if (value < 0)
            value = -value;
        mask = 0x7fffffffU >> Lzc(value);
    }
    return mask;
}

/* SF3 unit: particle_glass_pane_wall_shatter | ParticleGlassPaneWallShatter */
/* Adapted from the MIT SF2 team source src/recovered/sf2_particle_glass_pane_wall_shatter.c.
 * FORCED: register bindings, typed aliases, volatile accesses, shaped locals and
 * empty compiler constraints preserve the PS1 allocation and scheduling. */
#include "sf3/recovered.h"

void *ParticleGlassPaneWallShatter(int32_t shooter, uint8_t *object, int32_t *low, int32_t *high,
                                   const int32_t *volatile direction)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vector;
    typedef struct {
        int16_t x, y, width, height, clutX, clutY, pad[2];
    } Texture;
    typedef struct Particle {
        int32_t x, y, z;
        int32_t pad0;
        int32_t dx, dy, dz;
        struct Particle *next;
        int32_t pad;
        uint16_t random;
        uint16_t pad2;
        uint8_t shade;
        uint8_t pad3;
        uint16_t angle, rotation;
        uint8_t pad4[2];
        uint8_t polygon[40];
        uint16_t colors[7];
    } Particle;
    typedef struct {
        Particle *first;
        uint8_t pad[32];
        int16_t angle;
        uint8_t pad2[6];
        uint8_t size, plane, special;
    } Group;
    extern uint8_t *gameObjectsInfo;
    extern uint8_t **glassObjects __asm__("gGobjArray");
    extern int16_t *gPlayerInfo, *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t glassLevel;
    extern int16_t D_80122502, D_80122504, D_80122506, D_80122508;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void particleGlassVRamSetup(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern int32_t EGSDisplayGetGMDTextureInfo(int32_t, Texture *);
    extern int32_t particleMakeMask(int32_t);
    extern void ParticleInitDirectionZero(void);
    extern void ParticleInitEmitterMask(Vector *, Vector *);
    extern Group *glassParticleStart(int32_t, int32_t, int32_t) __asm__("ParticleStart");
    extern void particleGlassTexture(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    struct {
        Vector center, size, normal;
        Texture texture;
    } frame;
    register int32_t plane __asm__("$22") = shooter;
    register int32_t *corner __asm__("$20") = low;
    register int32_t *other __asm__("$19") = high;
    register uint32_t textured __asm__("$23") = 0;
    int32_t shift = 1;
    int32_t special;
    register int size __asm__("$18");
    register int level __asm__("$21");
    register int16_t *current __asm__("$20");
    register int32_t extentX __asm__("$17");
    register int32_t extentY __asm__("$21");
    register int32_t extentZ __asm__("$16");
    register int32_t push __asm__("$19");
    register Group *group __asm__("$17");
    register volatile Particle *shard __asm__("$16");
    register int kind __asm__("$4");
    register uint8_t *info __asm__("$2");
    int glassKind;
    register int flags __asm__("$2");
    register int specialValue __asm__("$9");

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define TEX_BOUNDS(x, y, w, h)                                                                               \
    do {                                                                                                     \
        register int32_t textureX __asm__("$2") = (x);                                                       \
        register int32_t textureY __asm__("$3") = (y);                                                       \
        __asm__("" : "=r"(textureX), "=r"(textureY) : "0"(textureX), "1"(textureY));                         \
        *(volatile int16_t *)&D_80122506 = (w);                                                              \
        *(volatile int16_t *)&D_80122508 = (h);                                                              \
        *(volatile int16_t *)&D_80122502 = textureX;                                                         \
        *(volatile int16_t *)&D_80122504 = textureY;                                                         \
    } while (0)
    KEEP(plane);
    KEEP(corner);
    KEEP(other);
    KEEP(textured);
    KEEP(shift);
    __asm__("" : : "m"(frame));
    special = 0;
    __asm__("" : : "m"(special));
    info = (uint8_t *)(S16(object, 2) * 76 + (uintptr_t)gameObjectsInfo);
    kind = info[42];
    glassKind = 97;
    size = 6;
    if (kind == glassKind) {
        __asm__("" : : "r"(info));
        textured = 0x10000;
        shift = 2;
        specialValue = 16;
        special = specialValue;
    } else {
        int otherKind = 125;
        if (kind == otherKind && glassLevel == 40) {
            particleGlassVRamSetup(624, 448, 32, 64, 768, 508, 0);
            textured = 0x10000;
        } else if (object) {
            uint8_t *model = PTR(PTR(object, 8), 16);
            if ((*(uint32_t *)(model + 40) & 0x4000000U) &&
                EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 32), &frame.texture) == 0) {
                textured = 0x10000;
                particleGlassVRamSetup(frame.texture.x, frame.texture.y, frame.texture.width,
                                       frame.texture.height, frame.texture.clutX, frame.texture.clutY, 1);
            }
        }
    }

    {
        register int32_t maxX __asm__("$2") = other[0];
        register int32_t minX __asm__("$3") = corner[0];
        register int32_t minZ __asm__("$5") = corner[2];
        register int32_t maxY __asm__("$3");
        register int32_t minY __asm__("$2");
        register int32_t maxZ __asm__("$2");
        __asm__("" : "=r"(maxX), "=r"(minX), "=r"(minZ) : "0"(maxX), "1"(minX), "2"(minZ));
        maxX -= minX;
        KEEP(maxX);
        extentX = maxX;
        if (maxX < 0)
            extentX = -extentX;
        KEEP(extentX);
        maxY = other[1];
        minY = corner[1];
        __asm__("" : "=r"(maxY), "=r"(minY) : "0"(maxY), "1"(minY));
        maxY -= minY;
        KEEP(maxY);
        maxZ = other[2];
        KEEP(maxZ);
        extentY = maxY;
        if (maxY < 0)
            extentY = -extentY;
        KEEP(extentY);
        maxZ -= minZ;
        KEEP(maxZ);
        extentZ = maxZ;
        if (maxZ < 0)
            extentZ = -extentZ;
        KEEP(extentZ);
    }
    frame.size.x = particleMakeMask(extentX);
    frame.size.y = particleMakeMask(extentY);
    frame.size.z = particleMakeMask(extentZ);
    frame.center.x = (corner[0] + other[0]) >> 1;
    frame.center.y = (corner[1] + other[1]) >> 1;
    frame.center.z = (corner[2] + other[2]) >> 1;
    if (plane >= 0) {
        uint8_t *actor = glassObjects[plane];
        uint8_t *matrix;
        if (plane == gPlayerInfo[1] || (gMultiPlayerFlag && plane == gPlayer2Info[1]))
            matrix = PTR(PTR(PTR(PTR(actor, 32), 248), 0), 0);
        else
            matrix = PTR(PTR(actor, 8), 12);
        frame.normal.x = S16(matrix, 4);
        frame.normal.y = S16(matrix, 10);
        __asm__("" : : "m"(frame.normal.y));
        frame.normal.z = S16(matrix, 16);
        frame.normal.y = -frame.normal.y;
    } else {
        register const Vector *dir __asm__("$9") = (const Vector *)direction;
        KEEP(dir);
        frame.normal = *dir;
    }
    /* Level 28 overrides the texture and shard size before choosing the pane axis. */
    if (glassLevel == 28) {
        shift = 3;
        particleGlassVRamSetup(256, 225, 32, 128, 768, 508, 1);
        textured = 0x10000;
        size = 16;
    }
    if (extentZ < extentX && extentZ < extentY) {
        plane = 3;
        push = frame.normal.z < 0 ? -16 : 16;
        extentZ = extentY;
        if (textured) {
            TEX_BOUNDS(corner[0], corner[1], extentX, extentY);
            __asm__ volatile("" : : : "memory");
        }
    } else if (extentX < extentZ && extentX < extentY) {
        plane = 6;
        push = frame.normal.x < 0 ? -16 : 16;
        extentX = extentZ;
        if (textured)
            TEX_BOUNDS(corner[2], corner[1], extentZ, extentY);
        extentZ = extentY;
    } else {
        plane = 5;
        push = frame.normal.y < 0 ? -16 : 16;
        if (textured)
            TEX_BOUNDS(corner[0], corner[2], extentX, extentZ);
    }
    ParticleInitDirectionZero();
    ParticleInitEmitterMask(&frame.center, &frame.size);
    ParticleInitAngle(0x555, 0, 0);
    {
        register int life __asm__("$4") = 4;
        register int color __asm__("$5");
        if (textured) {
            KEEP(life);
            color = 0x3f3f3f;
        } else {
            KEEP(life);
            color = 0xbf9f9f;
        }
        level = 28;
        ParticleInitLifeColor(life, color);
    }
    KEEP(level);
    flags = textured | 32;
    KEEP(flags);
    particleInitFlag = flags;
    current = &glassLevel;
    KEEP(current);
    {
        register int now __asm__("$2") = *current;
        KEEP(now);
        particleInitRadius = size;
        if (now == level) {
            ParticleInitLifeColor(12, 0x3f3f3f);
            extentZ = 120;
            extentX = 120;
        }
    }
    group = glassParticleStart((extentX + extentZ) >> 2, 7, 3);
    KEEP(group);
    if (group) {
        register int32_t upShift __asm__("$20");
        group->plane = plane;
        specialValue = *(volatile uint8_t *)&special;
        KEEP(specialValue);
        group->special = specialValue;
        group->angle = 0;
        shard = group->first;
        if (*current == level)
            group->angle = -10518;
        group->size = size;
        if (!shard)
            goto done;
        {
            register int32_t wordBits __asm__("$2") = 12;
            KEEP(wordBits);
            upShift = wordBits - shift;
        }
        KEEP(upShift);
        do {
            register int32_t tx __asm__("$7");
            register int32_t ty __asm__("$8");
            register int32_t xVelocity __asm__("$2");
            if (plane == 3) {
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t center __asm__("$3");
                tx = shard->x;
                x = shard->x;
                center = frame.center.x;
                ty = shard->y;
                x -= center;
                KEEP(x);
                y = shard->y;
                shard->dx = x >> shift;
                x = frame.center.y;
                shard->dz = push;
                y -= x;
                xVelocity = shard->dx;
                ((Particle *)shard)->dy = (uint32_t)y << upShift;
            } else if (plane == 6) {
                register int32_t coord __asm__("$2") = shard->y;
                register int32_t center __asm__("$3");
                shard->dx = push;
                center = frame.center.y;
                tx = shard->z;
                shard->dy = (uint32_t)(coord - center) << upShift;
                coord = shard->z;
                center = frame.center.z;
                ty = shard->y;
                xVelocity = (coord - center) >> shift;
                ((Particle *)shard)->dz = xVelocity;
            } else {
                register int32_t vertical __asm__("$2") = (uint32_t)push << 12;
                register int32_t coord __asm__("$3");
                register int32_t center __asm__("$4");
                KEEP(vertical);
                tx = shard->x;
                coord = shard->x;
                center = frame.center.x;
                shard->dy = vertical;
                shard->dx = (coord - center) >> shift;
                coord = shard->z;
                vertical = frame.center.z;
                ty = shard->z;
                coord -= vertical;
                KEEP(coord);
                xVelocity = shard->dx;
                shard->dz = coord >> shift;
            }
            KEEP(xVelocity);
            xVelocity = -xVelocity;
            KEEP(xVelocity);
            shard->shade = xVelocity * 2;
            shard->angle = 0x555;
            shard->colors[0] = 0;
            shard->colors[1] = size;
            shard->colors[2] = 0;
            shard->colors[3] = size;
            shard->colors[4] = 0;
            shard->rotation = 0xaaa;
            shard->colors[5] = size;
            ((Particle *)shard)->colors[6] = 0;
            if (textured) {
                register uint8_t *poly __asm__("$4") = (uint8_t *)shard->polygon;
                register int32_t left __asm__("$5"), top __asm__("$6"), bottom __asm__("$2");
                KEEP(poly);
                left = tx - size;
                KEEP(left);
                top = ty - size;
                KEEP(top);
                tx += size;
                KEEP(tx);
                bottom = ty + size;
                KEEP(bottom);
                particleGlassTexture(poly, left, top, tx, top, left, bottom);
            }
            shard->random = rand();
            shard = shard->next;
        } while (shard);
    }
done:
    return group;
#undef TEX_BOUNDS
#undef S16
#undef PTR
#undef KEEP
}

/* SF3 unit: particle_glass_pane_wall | ParticleGlassPaneWall */
/* ParticleGlassPaneWall 0x8007587C (2196 B): SF2 SYPHON.MAP name; fresh C from the SF3
   disassembly shaped after SF1's matched ParticleGlassPaneWall. Byte-exact vs SF3 retail. */
#include <stdint.h>

typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } PaneVec;
typedef struct { int32_t x; int32_t y; int32_t z; } PaneVec3;
typedef struct { int16_t x; int16_t y; int16_t w; int16_t h; int16_t clut_x; int16_t clut_y; int16_t pad[2]; } PaneTexture;
typedef struct PaneParticle {
    uint8_t pad00[0x14];
    int32_t fall;
    uint8_t pad18[4];
    struct PaneParticle *next;
    uint8_t pad20[8];
    int8_t shade;
} PaneParticle;
typedef struct {
    PaneParticle *first;
    uint8_t pad04[0x20];
    int16_t angle;
    int16_t floor;
    uint8_t pad28[5];
    uint8_t mode;
    uint8_t flag;
} PaneGroup;
typedef struct { uint8_t pad[4]; struct { uint8_t pad[10]; int16_t y; } *point; } PanePath;

extern int16_t sf3_level_index;
extern PaneVec sf_splash_direction_8010a810;
extern uint8_t **gGobjArray;
extern int16_t *gPlayerInfo;
extern int16_t *gPlayer2Info;
extern uint8_t gMultiPlayerFlag;
extern int16_t particleFloorY;
extern int32_t particleInitFlag;
extern int16_t particleInitRadius;
extern int16_t numActiveParticles;
extern int16_t D_80122502;
extern int16_t D_80122504;
extern int16_t D_80122506;
extern int16_t D_80122508;
extern int rand(void);
extern int abs(int);
extern int32_t EGSDisplayGetGMDTextureInfo(int32_t texture, PaneTexture *out);
extern void particleGlassVRamSetup(int32_t x, int32_t y, int32_t w, int32_t h, int32_t clut_x, int32_t clut_y, int32_t mode);
extern PaneGroup *ParticleGlassPaneWallShatter(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir);
extern void LevelGetPathInfo(int32_t id, int32_t *type, PanePath **path);
extern int32_t ParticleFindFloor(int32_t y);
extern int32_t particleMakeMask(int32_t extent);
extern void ParticleInitEmitterMask(PaneVec *origin, PaneVec *mask);
extern void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, PaneVec *size);
extern void ParticleInitAngle(int32_t a, int32_t b, int32_t c);
extern void ParticleInitLifeColor(int32_t life, int32_t color);
extern void ParticleInitDirection(PaneVec *dir, int32_t a, int32_t b);
extern PaneGroup *ParticleStart(int32_t count, int32_t type, int32_t mode);
extern void ParticleBuildGlass(PaneParticle *p, PaneVec *pos, PaneVec *edge, PaneVec *center, int32_t plane, int32_t textured);

PaneGroup *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir)
{
    PaneVec center;
    PaneVec size;
    PaneVec push = sf_splash_direction_8010a810;
    PaneVec delta;
    PaneTexture tex;
    int32_t type;
    PanePath *path;
    int32_t id;
    /* SF1 register-variable hint (no instructions emitted): retail shares $s3 between
       shooter and g; without it gcc 2.7.2 global-alloc gives g $s5 (41 diffs). */
    register PaneGroup *g __asm__("$19");
    PaneGroup *p;
    PaneParticle *s;
    uint8_t *model;
    int32_t flag;
    int32_t plane;
    int32_t rows;
    int32_t cols;
    int32_t textured;
    int32_t floor;
    int32_t dx, dy, dz;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t r;
    int32_t i;

    flag = 0;
    textured = 0;
    if (obj != 0 && (*(uint32_t *)((model = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10)) + 0x28) & 0x4000000)
        && EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 0x20), &tex) == 0) {
        textured = 0x10000;
        particleGlassVRamSetup(tex.x, tex.y, tex.w, tex.h, tex.clut_x, tex.clut_y, 1);
    } else if (sf3_level_index == 0x1C) {
        return ParticleGlassPaneWallShatter(shooter, obj, min, max, dir);
    }
    id = *(int16_t *)(obj + 2);
    dx = abs(max[0] - min[0]);
    path = 0;
    dy = max[1] - min[1];
    LevelGetPathInfo(id, &type, &path);
    if (path != 0 && sf3_level_index < 0x13) {
        floor = path->point->y + 0x20;
    } else {
        floor = dy > 0 ? min[1] : max[1];
        if ((shooter == gPlayerInfo[1] || (gMultiPlayerFlag != 0 && shooter == gPlayer2Info[1]))
            && particleFloorY < floor - 0x20)
            flag = 16;
        if (sf3_level_index == 7)
            floor -= 0xE0;
        else if (sf3_level_index != 0x1C)
            floor = ParticleFindFloor(floor);
    }
    dz = abs(max[2] - min[2]);
    size.x = particleMakeMask(dx);
    size.y = particleMakeMask(dy);
    size.z = particleMakeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    particleInitRadius = size.y >> 2;
    if (shooter >= 0) {
        PaneVec3 spos;
        int32_t *at = (int32_t *)*(uint8_t **)(*(uint8_t **)(gGobjArray[shooter] + 8) + 0xC);
        spos.x = at[5];
        spos.y = at[6];
        spos.z = at[7];
        spos.y = -spos.y;
        delta.x = spos.x - center.x;
        delta.y = spos.y - center.y;
        delta.z = spos.z - center.z;
    } else {
        delta = *(PaneVec *)dir;
    }
    if (dz < dx) {
        plane = 3;
        if (textured) {
            D_80122502 = min[0];
            D_80122504 = min[1];
            D_80122506 = dx;
            D_80122508 = dy;
        }
    } else {
        plane = 6;
        if (textured) {
            D_80122502 = min[2];
            D_80122504 = min[1];
            D_80122506 = dz;
            D_80122508 = dy;
        }
    }
    rows = (rand() & 1) + 2;
    cols = rows - (rand() & 1);
    if (cols < 2)
        cols = 1;
    ParticleInitEmitterXZPlane(min, max, &size);
    ParticleInitAngle(0x555, 0, 0);
    if (textured == 0)
        ParticleInitLifeColor(1, 0xBF9F9F);
    else
        ParticleInitLifeColor(1, 0x3F3F3F);
    particleInitFlag = textured | 0x581;
    ParticleInitDirection(&push, 0x1FF, 0);
    g = ParticleStart((rows + cols) * 2, 7, 3);
    if (g != 0) {
        g->flag = flag;
        g->floor = floor;
    }
    if (numActiveParticles + 12 < 0x5A) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        particleInitFlag = 0x501;
        ParticleInitDirection(&push, 0, 0);
        particleInitRadius = size.y >> 3;
        p = ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2996;
            p->floor = floor;
        }
        p = ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2816;
            p->floor = floor;
        }
    }
    if (g != 0 && (s = g->first) != 0) {
        PaneVec pos;
        PaneVec edge;

        g->mode = plane;
        rand();
        stepY = (max[1] - min[1]) / rows;
        edge.x = 0;
        edge.z = 0;
        pos.y = min[1];
        for (i = 0; i < rows; i++) {
            r = (rand() & 7) + 7;
            edge.y = (r * stepY) >> 4;
            pos.x = min[0];
            pos.z = min[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = -(rand() & 0x1F);
            s = s->next;
            if (s == 0)
                return g;
            pos.x = max[0];
            pos.z = max[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.y += stepY;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = rand() & 0x1F;
            s = s->next;
            if (s == 0)
                return g;
        }
        stepX = (max[0] - min[0]) / cols;
        stepZ = (max[2] - min[2]) / cols;
        edge.y = 0;
        pos.x = min[0];
        pos.z = min[2];
        for (i = 0; i < cols; i++) {
            pos.y = min[1];
            r = (rand() & 7) + 7;
            edge.x = (r * stepX) >> 4;
            edge.z = (r * stepZ) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            pos.y = max[1];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.x += stepX;
            pos.z += stepZ;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            s = s->next;
            if (s == 0)
                return g;
        }
    }
    return g;
}

/* SF3 unit: particle_glass_pane_ceiling | ParticleGlassPaneCeiling */
/* 0x80076110: ParticleGlassPaneCeiling (MAP order: after ParticleGlassPaneWall 0x8007587C).
 * Shatters a ceiling glass pane: resolves the drop floor from the object's path (or the level-specific
 * fallbacks / ParticleFindFloor), sizes the emitter from the pane extents, spawns the shard group plus two
 * dust puffs when the particle budget allows, then seeds the two pane edge rows through ParticleBuildGlass
 * with a random fall speed and shade. Shape follows SF1's matched ParticleGlassPaneWall (0x80052480);
 * reconstructed against US retail. Built with --expand-div (div trap checks present in retail). */
#include <stdint.h>

typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } GlassVec;
typedef struct GlassParticle {
    uint8_t pad00[0x14];
    int32_t fall;
    uint8_t pad18[4];
    struct GlassParticle *next;
    uint8_t pad20[8];
    uint8_t shade;
} GlassParticle;
typedef struct {
    GlassParticle *first;
    uint8_t pad04[0x20];
    int16_t angle;
    int16_t floor;
    uint8_t pad28[5];
    uint8_t mode;
} GlassGroup;
typedef struct { uint8_t pad[4]; struct { uint8_t pad[10]; int16_t y; } *point; } GlassPath;

extern int16_t sf3_level_index;
extern int32_t D_80117AD8[];
extern int32_t particleInitFlag;
extern int16_t particleInitRadius;
extern int16_t numActiveParticles;
extern int rand(void);
extern int abs(int);
extern void LevelGetPathInfo(int32_t id, int32_t *type, GlassPath **path);
extern int32_t ParticleFindFloor(int32_t y);
extern int32_t particleMakeMask(int32_t extent);
extern void ParticleInitEmitterMask(GlassVec *origin, GlassVec *mask);
extern void ParticleInitAngle(int32_t a, int32_t b, int32_t c);
extern void ParticleInitLifeColor(int32_t life, int32_t color);
extern void ParticleInitDirection(int32_t *dir, int32_t a, int32_t b);
extern GlassGroup *ParticleStart(int32_t count, int32_t type, int32_t mode);
extern void ParticleBuildGlass(GlassParticle *p, GlassVec *pos, GlassVec *edge, GlassVec *center, int32_t plane, int32_t textured);

GlassGroup *ParticleGlassPaneCeiling(int32_t id, int32_t gobjId, int32_t *min, int32_t *max)
{
    GlassVec center;
    GlassVec size;
    int32_t type;
    GlassPath *path;
    GlassGroup *g;
    GlassGroup *p;
    GlassParticle *s;
    int32_t floor;
    int32_t dx, dy, dz;
    int32_t cols;
    int32_t rows;
    int32_t shade;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t r;
    int32_t i;

    path = 0;
    LevelGetPathInfo(gobjId, &type, &path);
    if (path != 0)
        floor = path->point->y + 0x20;
    else if (sf3_level_index == 0x10)
        floor = min[1] - 0x120;
    else if (sf3_level_index == 5)
        floor = min[1];
    else
        floor = ParticleFindFloor(min[1]);
    dx = abs(max[0] - min[0]);
    dy = abs(max[1] - min[1]);
    dz = abs(max[2] - min[2]);
    size.x = particleMakeMask(dx);
    size.y = particleMakeMask(dy);
    size.z = particleMakeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    cols = (rand() & 3) + 1;
    rows = (rand() & 3) + 1;
    ParticleInitEmitterMask(&center, &size);
    ParticleInitAngle(0x555, 0, 0);
    ParticleInitLifeColor(1, 0xBF9F9F);
    particleInitFlag = 0x581;
    ParticleInitDirection(D_80117AD8, 0, 0);
    particleInitRadius = size.x >> 2;
    g = ParticleStart((cols + rows) * 2, 7, 3);
    if (numActiveParticles + 12 < 0x5A) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        particleInitFlag = 0x501;
        particleInitRadius = size.x >> 4;
        p = ParticleStart(6, 7, 2);
        if (p != 0)
            p->angle = -0x2996;
        particleInitRadius = size.x >> 3;
        p = ParticleStart(6, 7, 2);
        if (p != 0) {
            p->angle = -0x2816;
            p->floor = floor;
        }
    }
    if (g != 0 && (s = g->first) != 0) {
        GlassVec pos;
        GlassVec edge;
        g->mode = 3;
        g->floor = floor;
        shade = rand() & 0x3F;
        stepY = (max[1] - min[1]) / cols;
        stepX = (max[0] - min[0]) / cols;
        edge.z = 0;
        pos.x = min[0];
        pos.y = min[1];
        for (i = 0; i < cols; i++) {
            pos.z = min[2];
            r = (rand() & 7) + 7;
            edge.x = (r * stepX) >> 4;
            edge.y = (r * stepY) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            pos.z = max[2];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            pos.x += stepX;
            pos.y += stepY;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            s = s->next;
            if (s == 0)
                return g;
        }
        stepY = (max[1] - min[1]) / rows;
        stepZ = (max[2] - min[2]) / rows;
        edge.x = 0;
        pos.y = min[1];
        pos.z = min[2];
        for (i = 0; i < rows; i++) {
            pos.x = min[0];
            r = (rand() & 7) + 7;
            edge.y = (r * stepY) >> 4;
            edge.z = (r * stepZ) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            pos.x = max[0];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            pos.y += stepY;
            pos.z += stepZ;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            s = s->next;
            if (s == 0)
                return g;
        }
        }
    return g;
}


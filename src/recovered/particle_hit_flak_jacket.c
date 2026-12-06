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

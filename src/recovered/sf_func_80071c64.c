/* sf_func_80071C64: ported from SF2 src/recovered/sf2_sweep_round7.c (sf_func_8006F870, 996 bytes; SF2 main 7e9def8)
 * onto its normalized-shape SF3 twin. SF3 moves the character-info fields +0x18 (0xE0 -> 0xF8, 0x204 -> 0x21C).
 * The routine is not in the January SYPHON.MAP, so it keeps an address name. */
#include "sf2/recovered.h"
#undef BFT

/* sf_func_80071C64: bullet-impact particle burst. Emits the hit spray along the surface normal, then a blood or secondary spray depending on whether the hit gobj is an NPC or a player. */
void *sf_func_80071C64(int32_t owner, int32_t gidx, int32_t *pos, uint32_t *dir) {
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

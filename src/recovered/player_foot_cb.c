/* SF3 MAIN 0x8003C7C0: ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_8003B85C) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 has no AirbasexLeafActive branch, plays footstep songs 0x16/0x17 (SF2 0x2B/0x2A) when save bit 0x24 is set, and drops SF2's level-8 deep-footprint test.
 * Renamed SF2-address labels: D_8011F6B0->D_80122400, D_8011F828->D_80122578, D_8012B094->D_8012E32C. */
#include "sf2/recovered.h"

void PlayerFootCB(int16_t idx, int32_t unused1, int32_t unused2, uint8_t right) {
    typedef struct {
        int32_t w[4];
    } SfFootPos;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int16_t gSysInfo[];
    extern int16_t D_80122400;
    extern uint8_t D_80122578;
    extern uint8_t *gLevData2;
    extern uint8_t D_8012E32C[];
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysSoundGetSongVolPan(int32_t, int32_t, uint8_t *, int16_t *, int16_t *);
    extern void SysSoundPlaySongVolPan(int32_t, int32_t, int32_t, int32_t);
    extern void EGSDisplayRegisterFootprint(int32_t, uint8_t *, SfFootPos *);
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
    uint8_t *g;
    void *face;
    int32_t cls;
    int32_t song;
    uint8_t fx;
    int16_t vol;
    int16_t pan;
    int32_t tex;

    g = (uint8_t *)gGobjArray[idx];
    fx = 0;
    if (!(*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 2)) {
        return;
    }
    if (g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) {
        face = CollisionGobjGetFaceBelow(g);
        if (face) {
            uint8_t *bits;
            cls = CollisionAnimFaceGetTextureClass(face);
            bits = *(uint8_t **)(g + 0x10);
            if (!BFT(bits, 0x14)) {
                if (!BFT(bits, 0x24)) {
                    song = D_8012E32C[cls] + (right != 0);
                } else {
                    song = right ? 0x16 : 0x17;
                }
                SysPlaySong(0, song, g, 0);
            }
            if (!fx && D_80122400 != -1 && (cls == 0x12 || D_80122578 == 1)) {
                SysPostMessage(0x18, 4, right, D_80122400, 0, 0, 0, 0);
            }
        } else if (D_80122400 != -1 && D_80122578 == 1) {
            SysPostMessage(0x18, 4, right, D_80122400, 0, 0, 0, 0);
        }
    } else {
        uint8_t *bits = *(uint8_t **)(g + 0x10);
        if (!BFT(bits, 0x14)) {
        int32_t s2 = D_8012E32C[gLevData2[0x13]] + (right != 0);
        if (BFT(bits, 2)) {
            SysSoundGetSongVolPan(0, s2, g, &vol, &pan);
            vol >>= 1;
            SysSoundPlaySongVolPan(0, s2, vol, pan);
        } else {
            SysPlaySong(0, s2, g, 0);
        }
        }
    }
    if (fx || D_80122578 == 2) {
        SfFootPos pos;
        tex = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 8) + 0x18) + (right ? 0x1C : 4));
        { uint8_t *spr = SpriteFootFxTextureGet(right == 0);
        pos = *(SfFootPos *)(*(uint8_t **)(*(uint8_t **)(g + 0xC) + 0x158) + 0x88);
        EGSDisplayRegisterFootprint(tex, spr, &pos); }
    }
}

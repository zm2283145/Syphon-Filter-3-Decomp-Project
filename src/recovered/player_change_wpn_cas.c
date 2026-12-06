/* SF3 MAIN 0x8003E0C4: ported from SF2 src/recovered/sf2_sweep_round14.c (sf_func_8003D1CC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: the gobj sub-object weapon field is at +0xE4 (SF2 +0xCC); weapon ids renumbered 0x12->0x17, 0x13/0x14->0x1D/0x1E, 0x16/0x17->0x1F/0x20.
 * Renamed SF2-address labels: D_8012F630->D_80132B7C. */
#include "sf2/recovered.h"

/* PlayerChangeWpnCAS: Player/NPC weapon message handler: cancels a taser pause, re-opens the weapon menu on message 0x34 when the sniper/menu flags allow, and on message 0x26 cleans up, replaces the weapon and requests the matching CAS holster actions by weapon class. */
void PlayerChangeWpnCAS(int16_t id, int32_t msg) {
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t particleTaserState;
    extern uint8_t D_80132B7C[];
    extern void iPlayerOpenWeaponMenuCheck();
    extern void SniperSetMode(uint8_t *gobj, int32_t mode);
    extern void PlayerCleanupBeforeNastiness(uint8_t *gobj);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CASRequestAction(int16_t id, int32_t action);
#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
        (bits_[word_] & mask_) != 0; \
    })
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t kind;
    int32_t ok;
    int32_t mode;

    if (*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4) == 0x17 &&
        (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) && particleTaserState != 0) {
        sf2_pause_object_mode((SfAddress)gobj, 0);
    }
    if (msg != 0x26) {
        if (msg == 0x34) {
            uint32_t flags = *(uint32_t *)(gobj + 0x10);
            if (!BIT_ARRAY_TEST(flags, 24) || !BIT_ARRAY_TEST(flags, 9)) {
                if (BIT_ARRAY_TEST(*(uint32_t *)(gobj + 0x10), 9)) {
                    SniperSetMode(gobj, 0);
                }
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 8) = 0;
                EGSDisplayQueueInterrupt((SfAddress)iPlayerOpenWeaponMenuCheck, 1, (uint32_t)gobj);
            }
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            PlayerCleanupBeforeNastiness(gobj);
        }
        WeaponReplace(gobj);
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        ok = 0;
        if (kind == 0 || kind == 0x1D || kind == 0x1E || D_80132B7C[kind * 0x24] == 0 || kind == 0x1F || kind == 0x20) {
            ok = 1;
        }
        if (ok) {
            CASRequestAction(id, 0x2C);
        }
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        mode = ({ uint32_t t_ = *(uint32_t *)(D_80132B7C + kind * 0x24); (t_ >> 27) & 7; });
        switch (mode) {
        case 0:
            CASRequestAction(id, 0x27);
            break;
        case 1:
        c1:
            CASRequestAction(id, 0x28);
            break;
        case 2:
            CASRequestAction(id, 0x29);
            break;
        case 4:
            goto c1;
        }
    }
}

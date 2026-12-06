/* SF3 MAIN 0x800668F0: ported from SF2 src/recovered/sf2_sweep_round7.c (sf_func_800644AC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 has no multiplayer song lookup (SF2 calls an overlay routine when gMultiPlayerFlag is set), the weapon ids are renumbered 8->0x10, 9->0x11, 0x15->0x18, 0x16/0x17->0x1F/0x20, 0x1C->0x1B, and the player ammo array has 40 entries (weapon/display fields at +0xE4/+0xF0; SF2 34 entries, +0xCC/+0xD8). */
#include "sf2/recovered.h"

/* WeaponSubRound: fired-weapon handler. NPC shooters play the weapon song or sound, count down the refire latch and request the fire CAS action; players spend a round, play the shot and request a reload or clip-swap action when the clip runs dry. */
void WeaponSubRound(uint8_t *gobj, int32_t slot) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern struct {
        uint8_t pad0[0xC];
        uint8_t refire;
        uint8_t uses_ammo;
        uint8_t pad0e;
        uint8_t clips;
        uint8_t pad10[2];
        int8_t song;
        int8_t wpn_snd;
        int16_t npc_snd;
        uint8_t pad16[0xE];
    } gWeaponInfo[];
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysPlayWpnSnd(int32_t, int32_t, uint8_t *, int32_t);
    extern void WeaponDoFiredCallback(int32_t, int32_t);
    extern uint8_t WeaponReload(uint8_t *, int32_t);
    extern void WeaponPlayReloadSndCASAnimCB(int32_t, int32_t, int32_t);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void InterfaceWeaponDisplayUpdate(int32_t);
    extern int32_t CASRequestAction(int32_t, int32_t);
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
    struct {
        uint8_t pad0[0x44];
        struct { uint16_t clips; uint16_t rounds; } ammo[0x28];
        int32_t weapon;
        uint8_t padd0[8];
        int32_t display;
    } *mode;
    uint16_t *ammo;
    uint8_t *ai;
    int8_t snd;
    uint8_t fire;

    if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
        int32_t weapon;
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        snd = gWeaponInfo[weapon].wpn_snd;
        if (snd == -2) {
            SysPlaySong(1, gWeaponInfo[weapon].song, gobj, 0);
        } else if (snd >= 0) {
            SysPlayWpnSnd(1, snd, gobj, (*(int32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) << 20) >> 28);
        }
        WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
        if ((gWeaponInfo[weapon].clips & 7) || (fire = 1, weapon == 0x11)) {
            (*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8))[0x3A]--;
            ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            fire = 0;
            if (ai[0x3A] == 0) {
                fire = 1;
                ai[0x3A] = gWeaponInfo[weapon].refire;
            }
        }
        if (*(uint8_t **)(gobj + 0x10) && fire) {
            if (weapon != 0x10 && weapon != 0x18 && weapon != 0x1B) {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x3E;
            } else {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x55;
            }
            *(int8_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x34) = 0x14;
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            }
            CASRequestAction(*(int16_t *)(gobj + 2), *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30));
        }
    } else {
        int32_t weapon;
        mode = *(void **)(gobj + 0x20);
        weapon = slot;
        if (weapon == 0) {
            weapon = mode->weapon;
        }
        ammo = (uint16_t *)&mode->ammo[weapon];
        if (ammo[1] != 0) {
            if (gWeaponInfo[weapon].uses_ammo != 0) {
                ammo[1]--;
            }
            snd = gWeaponInfo[weapon].song;
            if (snd >= 0) {
                SysPlaySong(1, snd, gobj, 0);
                if ((uint32_t)(weapon - 0x1F) >= 2) {
                    NPCSoundGobj(2, *(int16_t *)(gobj + 2), 0, gWeaponInfo[weapon].npc_snd);
                    WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
                }
            }
        }
        if ((*(uint8_t **)(gobj + 0x10))[0xC] != 8
            && (!(gWeaponInfo[weapon].clips & 7) || (ammo[1] == 0 && ammo[0] != 0))) {
            if (weapon != 0x10 && weapon != 0x18 && weapon != 0x1B) {
                if (WeaponReload(gobj, weapon)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x3E);
                }
            } else {
                uint8_t *bits = *(uint8_t **)(gobj + 0x10);
                if (!BFT(bits, 3) && !BFT(bits, 2)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x55);
                } else if (weapon == 0x10) {
                    WeaponPlayReloadSndCASAnimCB(*(int16_t *)(gobj + 2), 0x55, 0);
                }
            }
        }
        InterfaceWeaponDisplayUpdate(mode->display);
    }
}

#include <stdint.h>

typedef struct SfPsVec { int32_t x, y, z, pad; } SfPsVec;
typedef struct SfPsWeapon {
    uint32_t w0 : 27;
    uint32_t hold : 3;
    uint32_t w0b : 2;
    uint32_t fireMode : 3;
    uint32_t w4b : 29;
    int16_t h8;
    int16_t kind;
    uint32_t w12a : 6;
    uint32_t nearDamage : 10;
    uint32_t farDamage : 10;
    uint32_t w12b : 6;
    uint32_t w16;
    uint32_t flash;
    uint8_t pad[12];
} SfPsWeapon;

typedef struct SfPsShoot {
    int32_t burst;
    uint32_t lastTick;
    int32_t held;
    uint32_t flags;
    int32_t w16;
    uint8_t *grenade;
    int32_t w24;
    SfPsVec aim;
    int16_t targetBone;
    int16_t targetId;
    union {
        uint32_t word;
        uint8_t byte[4];
    } state;
} SfPsShoot;

extern SfPsWeapon gWeaponInfo[];
extern uint8_t **gGobjArray;
extern uint32_t gExeTick;
extern uint32_t gSystemTick;
extern uint8_t gMultiPlayerFlag;
extern int16_t particleTaserState;
extern void (*D_80122360)(int32_t id, int32_t a);
extern int32_t D_80122344;
extern int32_t playerWeaponActionPending;
extern uint32_t D_8012234C;
extern uint8_t *D_80122350;

extern void WeaponTaser(uint8_t *obj, int32_t on);
extern void WeaponGetRounds(uint8_t *obj, int32_t weapon, int32_t *rounds, int32_t *clips);
extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
extern uint8_t iPlayerHandleWeapons(uint8_t *obj, int32_t weapon, int32_t rounds);
extern void CASRequestAction(int32_t id, int32_t action);
extern void PlayerShootCASAnimCB(int32_t id, int32_t a, int32_t b);
extern int32_t WeaponGetFireRate(int32_t weapon);
extern uint8_t GameSysIsTime(uint32_t tick, int32_t delay);
extern void WeaponSubRound(uint8_t *obj, int32_t a);
extern void EGSAnimGunFlash2(uint8_t *anim, int32_t a, uint32_t flash);
extern void SF3FOG_Arena1PlayPlayerCue(uint8_t *obj, int32_t a);
extern void sub_8004B64C(uint8_t *obj);
extern int32_t TargetShoot(uint8_t *obj, int32_t canHit, int32_t c);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(uint8_t *a, SfPsVec *b, int32_t *dist);
extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t damage, int16_t kind);
extern void SysPlaySong(int32_t a, int32_t song, int32_t c, int32_t d);
extern SfPsVec *SniperGetTarget(uint8_t *obj, int32_t *out);
extern void WeaponGrenadeGetThrowPointForTargetedGobj(uint8_t *gobj, SfPsVec *out);

#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define B(o, n) (*(uint8_t *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS (*(uint32_t **)(obj + 16))
#define PL P(obj, 32)
#define DAMAGE(v) ((v) == 1022 ? -2 : (v))

static inline int32_t dirBit(uint32_t *bits, int32_t idx)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        idx += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = idx >> 5;
    mask = 1u << (idx & 0x1f);
    return (bits[word] & mask) != 0;
}

/* FORCED: wrapper only steers - gWeaponInfo[weapon].fireMode written directly is not exact */
static inline uint32_t PsFireMode(int32_t weapon)
{
    return gWeaponInfo[weapon].fireMode;
}

void iPlayerShoot(uint8_t *obj, int32_t action)
{
    int32_t rounds, clips;
    SfPsShoot *si;
    int32_t weapon;

    weapon = W(PL, 228);
    si = (SfPsShoot *)(PL + 4);
    if (H(P(obj, 24), 8) <= 0 || (W(STATE, 8) & 0x30) || dirBit(FLAGS, 24) || dirBit(FLAGS, 19) ||
        W(P(PL, 248), 308) == 17 || (STATE[12] == 8 && (!dirBit(FLAGS, 21) || (uint32_t)(weapon - 31) < 2))) {
        if (action == 7) {
            WeaponTaser(obj, 0);
            si->flags |= 4;
        }
        si->burst = 0;
        return;
    }
    WeaponGetRounds(obj, weapon, &rounds, &clips);
    if (action == 6) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (weapon & 0xFFFF) | 0x2A0000, 0, 0, 0);
        if (iPlayerHandleWeapons(obj, weapon, rounds))
            return;
        if (W(PL, 540) == 0) {
            if (!dirBit(FLAGS, 8)) {
                CASRequestAction(H(obj, 2), 43);
                si->flags = (si->flags & ~3) | 1;
                if (STATE[12] == 8 || STATE[12] == 17)
                    PlayerShootCASAnimCB(H(obj, 2), 22, 1);
                return;
            }
            if (dirBit(FLAGS, 8) && !dirBit(FLAGS, 5) && !(W(STATE, 8) & 0x10)) {
                if (STATE[12] == 8 || STATE[12] == 17)
                    PlayerShootCASAnimCB(H(obj, 2), 22, 1);
                return;
            }
        }
        if (weapon == 23 && particleTaserState != 3) {
            WeaponTaser(obj, 1);
            return;
        }
        if (PsFireMode(weapon) == 1 || PsFireMode(weapon) == 2) {
            if (gWeaponInfo[weapon].hold == 1)
                CASRequestAction(H(obj, 2), 59);
            else if (gWeaponInfo[weapon].hold == 2)
                CASRequestAction(H(obj, 2), 60);
        }
        if (GameSysIsTime(si->lastTick, WeaponGetFireRate(weapon))) {
            if ((PsFireMode(weapon) == 0 && (si->flags & 4)) || PsFireMode(weapon) == 1 ||
                PsFireMode(weapon) == 2) {
                si->lastTick = gExeTick;
                si->flags &= ~4;
                if (rounds != 0) {
                    si->burst++;
                    WeaponSubRound(obj, 0);
                    EGSAnimGunFlash2(P(obj, 8), 3, gWeaponInfo[W(PL, 228)].flash);
                    if (gMultiPlayerFlag) {
                        if (D_80122350 != obj && gSystemTick - D_8012234C < 60) {
                            D_80122350 = obj;
                            D_8012234C = gSystemTick;
                            D_80122344++;
                        }
                        if (gSystemTick - D_8012234C >= 60)
                            D_80122344 = 0;
                        if (D_80122344 > 10) {
                            D_80122344 = 0;
                            SF3FOG_Arena1PlayPlayerCue(obj, 0);
                            D_8012234C = gSystemTick;
                        }
                        W(P(PL, 1380), 32)++;
                    }
                    if (W(PL, 540)) {
                        sub_8004B64C(obj);
                    } else if (TargetShoot(obj, 1, 0)) {
                        uint8_t *target = gGobjArray[H(P(obj, 20), 0)];
                        SfPsVec pos;
                        int32_t dist;
                        int32_t damage;
                        int32_t ext;
                        int32_t d;
                        /* FORCED: register hint - keeps r (the far result) in v0 like retail; plain 'int32_t r' = 5 words */
                        register int32_t r __asm__("$2");

                        if (D_80122360)
                            D_80122360(H(target, 2), 0);
                        if (P(target, 28)) {
                            dist = H(P(target, 28), 14);
                        } else {
                            uint8_t *frame = P(P(target, 8), 12);

                            pos.x = W(frame, 20);
                            pos.y = W(frame, 24);
                            pos.z = W(frame, 28);
                            pos.y = -pos.y;
                            EGSGeometry_GetFuzzyDistancePoint2Point(P(obj, 12), &pos, &dist);
                        }
                        if (dist < 961) {
                            /* FORCED: no-op (int16_t) casts on both bitfield loads - stop extract_bit_field targeting d (plain: 2944 B) */
                            d = (int16_t)gWeaponInfo[weapon].nearDamage;
                            if (d == 1022)
                                goto unhurt; /* FORCED: goto into the far arm's else to share r = -2 ('r = -2' in both arms not exact) */
                            damage = d;
                        } else {
                            d = (int16_t)gWeaponInfo[weapon].farDamage;
                            if (d != 1022) {
                                r = d;
                            } else {
                            unhurt:
                                r = -2;
                            }
                            damage = r;
                        }
                        /* FORCED: single-use temporary ext + empty asm use of d at the join - keeps the near and-result out of damage's register (see SF2 matcher D NOTES round 2) */
                        ext = (int16_t)damage;
                        __asm__ volatile ("" : : "r"(d));
                        DamageGOBJ(H(obj, 2), H(obj, 2), H(target, 2), ext, gWeaponInfo[weapon].kind);
                        playerWeaponActionPending++;
                        if (gMultiPlayerFlag)
                            W(P(PL, 1380), 36)++;
                    } else {
                        playerWeaponActionPending = 0;
                    }
                } else if (si->burst > 100) {
                    si->burst = 0;
                } else if (clips != 0 && STATE[12] != 8) {
                    WeaponSubRound(obj, 0);
                } else if (weapon != 0) {
                    SysPlaySong(1, 22, 0, 0);
                }
            }
        }
        if (si->burst == 101 || si->burst == 102)
            SysPostMessage(6, 4, H(obj, 2), H(obj, 2), 0, 0, 0, 0);
        else if (si->burst > 102)
            si->burst = 0;
    } else if (action == 7) {
        si->flags |= 4;
        si->state.word |= 1;
        if (weapon == 23) {
            WeaponTaser(obj, 0);
            si->state.byte[1] = 0;
            return;
        }
        if (dirBit(FLAGS, 10) || dirBit(FLAGS, 12) || dirBit(FLAGS, 32) || dirBit(FLAGS, 24)) {
            si->burst = 0;
            si->state.byte[1] = 0;
            return;
        }
        if ((uint32_t)(weapon - 31) < 2 && si->grenade[0] != 0 && rounds != 0 && !dirBit(FLAGS, 11)) {
            W(si->grenade, 4) = weapon;
            if (!(si->state.word & 2)) {
                si->held = gExeTick - si->lastTick;
                si->state.word |= 2;
            }
            if (si->state.byte[1] != 0) {
                si->state.word |= 4;
            } else if (W(PL, 540) && !(si->state.word & 4)) {
                int32_t spot;

                si->aim = *SniperGetTarget(obj, &spot);
                si->state.word |= 4;
            } else if (H(P(obj, 20), 0) >= 0 && !(si->state.word & 8)) {
                si->targetBone = H(P(obj, 20), 62);
                si->targetId = H(P(obj, 20), 0);
                si->state.word |= 8;
                WeaponGrenadeGetThrowPointForTargetedGobj(gGobjArray[si->targetId], &si->aim);
                si->state.word |= 4;
            }
            CASRequestAction(H(obj, 2), 116);
            si->state.byte[1] = 0;
            return;
        }
        if (PsFireMode(weapon) == 1 && rounds != 0 && si->burst < 3) {
            si->burst += 100;
            SysPostMessage(6, 4, H(obj, 2), H(obj, 2), 0, 0, 0, 0);
            si->state.byte[1] = 0;
            return;
        }
        si->burst = 0;
        si->state.byte[1] = 0;
    }
}

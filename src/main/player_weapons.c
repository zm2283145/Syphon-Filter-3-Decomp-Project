/* SF3 unit: weapon_shoot_cb | iWeaponShootCB */
#include "sf3/recovered.h"

void iWeaponShootCB(uint8_t *gobj)
{
    extern void CASRequestAction(int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    if (iBitArrayTest(8, *(uint32_t **)(gobj + 16))) {
        CASRequestAction(*(short *)(gobj + 2), 70);
        if ((*(int *)(*(uint8_t **)(gobj + 32) + 16) & 3) == 2 && *(int *)(*(uint8_t **)(gobj + 32) + 228) != 23)
            CASRequestAction(*(short *)(gobj + 2), 22);
    }
    *(int *)(*(uint8_t **)(gobj + 32) + 16) &= ~3;
}

/* SF3 unit: player_shoot_cas_anim_cb | PlayerShootCASAnimCB */
#include "sf3/recovered.h"

/* Bit-array test (iBitArrayTest shape, bits pointer first). */
static inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
{
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}/* PlayerShootCASAnimCB: SYPHON.MAP / SIPHON.MAP name (SF2 prototype by position, 492 bytes in both; SF1 counterpart
 * matched as PlayerShootCASAnimCB). CAS animation callback for a player shot: only for player 1 or 2; the shot delay is
 * 5, 20 or 10 ticks by the gobj state bits 1/2/3 (+3 with bit 20), then queues iWeaponShootCB once per request
 * (2-bit request state at +12 of the weapon record: 1 -> 2, 0 -> 3). */
void PlayerShootCASAnimCB(int16_t id)
{
    typedef struct { uint32_t pad[3]; uint32_t req : 2; uint32_t rest : 30; } ShotState;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern void iWeaponShootCB(void);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    ShotState *st = (ShotState *)(*(uint8_t **)(gobj + 32) + 4);
    uint32_t *bits;
    int32_t delay;

    if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info)
        return;
    delay = 20;
    bits = *(uint32_t **)(gobj + 16);
    if (iBitArrayTestBits(bits, 1))
        delay = 5;
    else if (iBitArrayTestBits(bits, 2))
        ;
    else if (iBitArrayTestBits(bits, 3))
        delay = 10;
    if (iBitArrayTestBits(*(uint32_t **)(gobj + 16), 20))
        delay += 3;
    if (st->req == 1) {
        EGSDisplayQueueInterrupt((SfAddress)iWeaponShootCB, delay, (uint32_t)gobj);
        st->req = 2;
    } else if (st->req == 0) {
        EGSDisplayQueueInterrupt((SfAddress)iWeaponShootCB, delay, (uint32_t)gobj);
        st->req = 3;
    }
}
/* SF3 unit: i_player_handle_weapons | iPlayerHandleWeapons */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

int32_t iPlayerHandleWeapons(uint8_t *player, uint32_t requested, int32_t started)
{
    extern int32_t weaponActionTick[] __asm__("gExeTick");
    extern int32_t playerWeaponActionPending;
    extern int16_t gPlayerActionRecordA, gPlayerActionRecordB;
    extern uint8_t playerWeaponActionReady[];
    extern int32_t LOSGetOverrideFlag(void);
    extern void iPlayerFindCloseTarget(uint8_t *player, uint32_t action);
    register uint32_t action __asm__("$17") = requested;
    register uint8_t *weapon __asm__("$16") = *(uint8_t **)(player + 0x20);
    register int32_t handled __asm__("$19");
    int32_t id, event;
    uint32_t resets;

    __asm__ ("" : "=r"(action) : "0"(action));
    resets = action - 31 < 2;
    handled = 1;
    if (resets) {
        if (started && (*(uint32_t *)(weapon + 0x34) & 1) &&
            **(uint8_t **)(weapon + 0x18)) {
            register uint32_t mask __asm__("$3") = ~1u;
            register uint32_t flags __asm__("$2");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            *(int32_t *)(weapon + 8) = weaponActionTick[0];
            __asm__ ("" : : : "memory");
            flags = *(uint32_t *)(weapon + 0x34) & mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            mask = ~2u;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            flags &= mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            mask = ~8u;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            flags &= mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            *(uint32_t *)(weapon + 0x34) = flags & ~4u;
        }
        if (playerWeaponActionPending)
            playerWeaponActionPending = 0;
        return handled;
    }

    if (action - 29 < 2) {
        register uint32_t key __asm__("$5") = *(uint32_t *)(player + 0x10);
        register int32_t index __asm__("$4");
        register uint32_t residue __asm__("$2") = key & 3;
        register uint32_t mask __asm__("$3");
        register uint32_t word __asm__("$2");
        __asm__ volatile ("" : "=r"(key), "=r"(residue) : "0"(key), "1"(residue));
        index = 29;
        if (residue) {
            index = (residue << 3) + 29;
            key &= ~3u;
        }
        __asm__ ("" : "=r"(key), "=r"(index) : "0"(key), "1"(index));
        word = (int32_t)index >> 5;
        index &= 31;
        mask = 1;
        __asm__ ("" : "=r"(word), "=r"(index), "=r"(mask) : "0"(word), "1"(index), "2"(mask));
        word = ((uint32_t *)(uintptr_t)key)[word];
        mask <<= index;
        __asm__ ("" : "=r"(word), "=r"(mask) : "0"(word), "1"(mask));
        if (!(word & mask) &&
            LOSGetOverrideFlag() == -1) {
            uint32_t flags = *(uint32_t *)(weapon + 0x10);
            if (flags & 4) {
                *(uint32_t *)(weapon + 0x10) = flags & ~4u;
                iPlayerFindCloseTarget(player, action);
            }
        }
        return handled;
    }

    if (action == 33) {
        register uint32_t key __asm__("$4") = *(uint32_t *)(player + 0x10);
        register uint32_t residue __asm__("$2") = key & 3;
        register int32_t index __asm__("$3") = 1;
        register uint32_t mask __asm__("$5") = 1;
        register uint32_t word __asm__("$2");
        if (residue) {
            residue <<= 3;
            __asm__ ("" : "=r"(residue) : "0"(residue));
            index = residue + 1;
            key &= ~3u;
        }
        __asm__ ("" : "=r"(key), "=r"(index), "=r"(mask) : "0"(key), "1"(index), "2"(mask));
        word = (int32_t)index >> 5;
        index &= 31;
        __asm__ ("" : "=r"(word), "=r"(index) : "0"(word), "1"(index));
        word = ((uint32_t *)(uintptr_t)key)[word];
        index = mask << index;
        __asm__ ("" : "=r"(word), "=r"(index) : "0"(word), "1"(index));
        if (word & index) {
            register int32_t invalid __asm__("$2") = -1;
            __asm__ ("" : "=r"(invalid) : "0"(invalid));
            id = gPlayerActionRecordA;
            __asm__ ("" : "=r"(handled) : "0"(handled));
            if (id != invalid) {
                event = 6;
                goto post;
            }
            return handled;
        }
    }
    if (action == 36) {
        id = gPlayerActionRecordB;
        if (id == -1)
            return handled;
        event = 6;
        __asm__ ("" : : "r"(id));
        goto post;
    }
    if (action == 34) {
        id = gPlayerActionRecordA;
        if (id == -1)
            return handled;
        event = 27;
post:
        SysPostMessage(event, 5, id, id, 0, 0, 0, 0);
        return handled;
    }
    {
        register uint32_t actionOffset __asm__("$2") = action * 8;
        register int32_t result __asm__("$3") = 0;
        __asm__ ("" : "=r"(actionOffset) : "0"(actionOffset));
        if (!playerWeaponActionReady[(actionOffset + action) * 4 + 2])
            result = action != 0;
        __asm__ ("" : "=r"(result) : "0"(result));
        handled = result;
        __asm__ ("" : "=r"(handled) : "0"(handled));
    }
    return handled;
}

/* SF3 unit: player_countdown_grenade_target_point_available_time_callback | iPlayerCountdownGrenadeTargetPointAvailableTime_Callback */
#include "sf3/recovered.h"

void iPlayerCountdownGrenadeTargetPointAvailableTime_Callback(uint32_t data)
{
    unsigned char *player = (unsigned char *)data;
    if (player[0x31]) {
        player[0x31]--;
        EGSDisplayQueueInterrupt((SfAddress)iPlayerCountdownGrenadeTargetPointAvailableTime_Callback, 1, data);
    } else {
        player[0x31] = 0;
    }
}

/* SF3 unit: i_player_shoot | iPlayerShoot */
#include "sf3/mission_names.h"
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
extern void MultiPlayerTrashTalk(uint8_t *obj, int32_t a);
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
                            MultiPlayerTrashTalk(obj, 0);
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

/* SF3 unit: player_determine_grenade_initial_conditions | PlayerDetermineGrenadeInitialConditions */
/* SF3 MAIN 0x80040884 (888 bytes). PlayerDetermineGrenadeInitialConditions: SF2 prototype SYPHON.MAP name (just
 * before WeaponDetermineGrenadeInitialVelocity, its callee). Takes the throw origin from the gobj frame chain
 * (+8 -> +0x18 -> +0x20, vector at +0x14, y negated). For a player gobj (gPlayerInfo[0] / [1] records) it moves the
 * origin half way to the hand bone, picks the target from the lock-on (+0x1C of the joystick block), the sniper
 * target or the aimed gobj with a hit-chance spread (or a held-time spread clamped to 20..80), and derives the speed
 * from the hold time ((held << 12) / 60 clamped to 0..0x800, + 0x28F). For an NPC it aims at the grenade
 * destination and uses 0x547 or 0xA8F by height. Fresh C from the SF3 disassembly. Keys: gPlayerInfo is the
 * 0x594-byte player record array used throughout this tree (struct member loads keep retail's alias ordering),
 * the origin copy goes through one temporary, the NPC arm re-tests the player records, and the clamp bounds are
 * held in locals as in a bounds-temporary clamp macro (no extra instructions). Field names are guesses. */
#include <stdint.h>

typedef struct { int32_t x, y, z, pad; } SfGrnVec;

extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
extern uint8_t **gGobjArray;
extern int32_t gExeTick;
extern SfGrnVec *SniperGetTarget(uint8_t *player, void *index);
extern uint8_t *npcFindGrenade(uint8_t *actor);
extern void npcGetGrenadeDestination(uint8_t *grenade, SfGrnVec *dest);
extern void WeaponDetermineGrenadeInitialVelocity(uint8_t *gobj, uint8_t *target, int32_t speed, int32_t spread,
                                                  SfGrnVec *targetPos, SfGrnVec *from, SfGrnVec *out);

void PlayerDetermineGrenadeInitialConditions(uint8_t *gobj, SfGrnVec *from, SfGrnVec *out)
{
    uint8_t *frame;
    SfGrnVec *src;
    int32_t v;
    uint8_t *target;
    int32_t speed;
    int32_t spread;
    SfGrnVec *targetPos;
    SfGrnVec dest;
    SfGrnVec hand;
    SfGrnVec half;
    int32_t index;
    uint8_t *info;
    uint8_t *joy;
    int32_t held;
    int32_t lim;

    src = (SfGrnVec *)(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20) + 0x14);
    v = src->x;
    from->x = v;
    v = src->y;
    from->y = v;
    v = src->z;
    from->z = v;
    target = 0;
    speed = 0x547;
    spread = 0;
    from->y = -from->y;
    targetPos = 0;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        info = *(uint8_t **)(gobj + 0x20);
        joy = info + 4;
        if (*(int32_t *)(info + 0x34) & 2)
            held = *(int32_t *)(info + 0xc);
        else
            held = gExeTick - *(int32_t *)(info + 8);
        frame = **(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18);
        hand.x = *(int32_t *)(frame + 0x14);
        hand.y = *(int32_t *)(frame + 0x18);
        hand.z = *(int32_t *)(frame + 0x1c);
        hand.y = -hand.y;
        half.x = hand.x - from->x;
        half.y = hand.y - from->y;
        half.z = hand.z - from->z;
        half.x /= 2;
        half.y /= 2;
        half.z /= 2;
        from->x += half.x;
        from->y += half.y;
        from->z += half.z;
        if (*(int32_t *)(joy + 0x30) & 4) {
            targetPos = (SfGrnVec *)(joy + 0x1c);
        } else if (*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21c)) {
            targetPos = SniperGetTarget(gobj, &index);
        } else {
            uint8_t *obj = *(uint8_t **)(gobj + 0x14);
            int32_t flags = *(int32_t *)(joy + 0x30);
            int32_t idx = *(int16_t *)obj;

            if (idx >= 0 || (flags & 8)) {
                int32_t hit;
                int32_t h;

                if (flags & 8) {
                    hit = *(int16_t *)(joy + 0x2c);
                    idx = *(int16_t *)(joy + 0x2e);
                } else {
                    hit = *(int16_t *)(obj + 0x3e);
                }
                h = 100;
                if (hit < 100)
                    h = hit;
                target = gGobjArray[idx];
                spread = ((100 - h) / 10) << 5;
            } else {
                int32_t m = 20;
                int32_t t;
                int32_t lo;

                if (m < held)
                    m = held;
                t = m;
                lo = 80;
                if (lo < t)
                    t = lo;
                spread = t << 5;
            }
        }
        lim = (held << 12) / 60;
        {
            int32_t z = 0;

            lim &= -(z < lim);
        }
        speed = 0x800;
        if (lim < 0x800)
            speed = lim;
        speed += 0x28f;
    } else if (gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj) {
        npcGetGrenadeDestination(npcFindGrenade(gobj), &dest);
        targetPos = &dest;
        speed = 0xa8f;
        if (dest.y - from->y < 480)
            speed = 0x547;
    }
    WeaponDetermineGrenadeInitialVelocity(gobj, target, speed, spread, targetPos, from, out);
}

/* SF3 unit: i_player_check_grenade_throw_interruption_callback | iPlayerCheckGrenadeThrowInterruptionCallback */
#include "sf3/recovered.h"

/* iPlayerCheckGrenadeThrowInterruptionCallback: SYPHON.MAP name. Display-interrupt callback while a grenade throw is armed:
 * unless the throw was released (player info +52 bit 0x20), it re-queues itself once (clearing bit 0x10) and otherwise
 * flags the throw as interrupted. */
void iPlayerCheckGrenadeThrowInterruptionCallback(uint8_t *gobj)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t flags = *(uint32_t *)(info + 52);

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(uint32_t *)(info + 52) = flags & ~0x10;
            EGSDisplayQueueInterrupt((SfAddress)iPlayerCheckGrenadeThrowInterruptionCallback, 1, (uint32_t)gobj);
        } else {
            **(uint8_t **)(info + 24) = 1;
        }
    }
}
/* SF3 unit: player_grenade_start_casanim_cb | PlayerGrenadeStartCASAnimCB */
#include "sf3/recovered.h"

/* PlayerGrenadeStartCASAnimCB: SYPHON.MAP name. Starts the grenade throw and, for either player, arms the throw (player
 * info +52: set 0x10, clear 0x20) and queues iPlayerCheckGrenadeThrowInterruptionCallback two frames later.
 * sf_gPlayer2Info is an AUTHORED name (second player record). */
void PlayerGrenadeStartCASAnimCB(int16_t id)
{
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info[];
    extern void WeaponStartThrowGrenade(uint8_t *gobj);
    extern void iPlayerCheckGrenadeThrowInterruptionCallback(uint8_t *gobj);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    WeaponStartThrowGrenade(gobj);
    if (gobj == gPlayerInfo_p[0] || gobj == sf_gPlayer2Info[0]) {
        uint8_t *info = *(uint8_t **)(gobj + 32);
        *(uint32_t *)(info + 52) = (*(uint32_t *)(info + 52) | 0x10) & ~0x20;
        EGSDisplayQueueInterrupt((SfAddress)iPlayerCheckGrenadeThrowInterruptionCallback, 2, (uint32_t)gobj);
    }
}
/* SF3 unit: player_grenade_continue_cas_anim_cb | PlayerGrenadeContinueCASAnimCB */
#include "sf3/recovered.h"

/* Adapted from SF2 src/recovered/sf2_player_grenade_continue_cas_anim_cb.c:
 * SF3 player records are 0x594 bytes; gGobjArrayFar aliases gGobjArray with
 * an incomplete type (absolute addressing). Names from the SF2 SYPHON.MAP. */
extern SfAddress *gGobjArrayFar[];

void PlayerGrenadeContinueCASAnimCB(short id)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    char *gobj = (char *)gGobjArrayFar[0][id];
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        *(unsigned int *)(*(char **)(gobj + 0x20) + 0x34) |= 0x10;
}
/* SF3 unit: player_grenade_release_casanim_cb | PlayerGrenadeReleaseCASAnimCB */
#include "sf3/recovered.h"

/* PlayerGrenadeReleaseCASAnimCB: SYPHON.MAP name. Works out the grenade's initial position and velocity, throws it and,
 * for either player, marks the throw as released (player info +52: clear 0x10, set 0x20). sf_gPlayer2Info is an
 * AUTHORED name (second player record). */
void PlayerGrenadeReleaseCASAnimCB(int16_t id)
{
    typedef struct { int32_t w[4]; } SfVec16;
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info[];
    extern void PlayerDetermineGrenadeInitialConditions(uint8_t *gobj, SfVec16 *pos, SfVec16 *vel);
    extern void WeaponThrowGrenade(uint8_t *gobj, SfVec16 *pos, SfVec16 *vel);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    SfVec16 pos;
    SfVec16 vel;

    PlayerDetermineGrenadeInitialConditions(gobj, &pos, &vel);
    WeaponThrowGrenade(gobj, &pos, &vel);
    if (gobj == gPlayerInfo_p[0] || gobj == sf_gPlayer2Info[0]) {
        uint8_t *info = *(uint8_t **)(gobj + 32);
        *(uint32_t *)(info + 52) = (*(uint32_t *)(info + 52) & ~0x10) | 0x20;
    }
}
/* SF3 unit: i_weapon_grenade_cb | iWeaponGrenadeCB */
#include "sf3/recovered.h"

/* iWeaponGrenadeCB: SYPHON.MAP name. Per-tick grenade timer callback: after 61 ticks the grenade explodes (gas cloud
 * for weapon 32), leaves the movement list, posts the explosion message and, for a player thrower, consumes the round;
 * before that a landed grenade alerts NPCs (forcing detonation for gas or in multiplayer), plays its bounce sound,
 * spawns the fuse particle and re-queues itself. */
void iWeaponGrenadeCB(uint8_t *grenade)
{
    typedef struct { int v[4]; } Vec4;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t npcGrenadeThrowerID[];
    extern void EGSDisplayDeleteAnim(uint8_t *camera, int anim);
    extern void DamageGasCloud(int id, Vec4 *pos, int a, int weapon);
    extern void DamageExplosion(int id, Vec4 *pos, int a);
    extern void MovementRemoveGobj_l(uint8_t *gobj) __asm__("MovementRemoveGobj");
    extern void WeaponSubRound(uint8_t *gobj, int weapon);
    extern void NPCGrenadeLanded(uint8_t *grenade, int npc);
    extern void SysPlaySong(int a, int song, uint8_t *gobj, int d);
    extern void ParticleFuse(Vec4 *pos);
    uint8_t *g;
    Vec4 pos;
    int weapon;
    int id;

    pos = *(Vec4 *)*(uint8_t **)(grenade + 12);
    weapon = *(int *)(grenade + 4);
    g = grenade;
    if (gMultiPlayerFlag) {
        if (grenade == gPlayerInfo[6]) {
            id = *(int16_t *)(gPlayerInfo[0] + 2);
        } else {
            id = *(int16_t *)(sf_gPlayer2Info + 2);
        }
    } else if (grenade == gPlayerInfo[6]) {
        id = *(int16_t *)(gPlayerInfo[0] + 2);
    } else {
        id = npcGrenadeThrowerID[grenade[37]];
    }
    if (*(int *)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo[0] + 32) + 244) + 472) == 18 &&
        (id == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2)))) {
        EGSDisplayDeleteAnim(gCameraArray, *(int *)(g + 8));
        MovementRemoveGobj_l(g);
        g[0] = 1;
        return;
    }
    if (g[1]++ > 60) {
        EGSDisplayDeleteAnim(gCameraArray, *(int *)(g + 8));
        pos = *(Vec4 *)*(uint8_t **)(g + 12);
        if (weapon == 32) {
            DamageGasCloud(id, &pos, 1, 32);
        } else {
            DamageExplosion(id, &pos, 1);
        }
        MovementRemoveGobj_l(g);
        g[0] = 1;
        SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)id | 0x180000, 0, 0, 0);
        if (id == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2))) {
            WeaponSubRound((uint8_t *)gGobjArray[id], weapon);
        }
    } else {
        if (*(uint32_t *)(*(uint8_t **)(g + 12) + 340) & 0x100000) {
            NPCGrenadeLanded(g, id == *(int16_t *)(gPlayerInfo[0] + 2) ? 0 : !gMultiPlayerFlag ? 1 : id != *(int16_t *)(sf_gPlayer2Info + 2));
            if (weapon == 32 || gMultiPlayerFlag) {
                g[1] = 61;
            }
        }
        if (*(uint32_t *)(*(uint8_t **)(g + 12) + 340) & 0x400) {
            SysPlaySong(1, 16, g, 0);
        }
        ParticleFuse(&pos);
        EGSDisplayQueueInterrupt((SfAddress)iWeaponGrenadeCB, 1, (uint32_t)grenade);
    }
}



/* SF3 unit: physics_calculate_initial_velocity_for_trajectory | PhysicsCalculateInitialVelocityForTrajectory */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80041190 (1152 bytes). PhysicsCalculateInitialVelocityForTrajectory: SF2 prototype SYPHON.MAP name
 * (SF2 0x8003F00C, same 0x480 size, just before WeaponDetermineGrenadeInitialVelocity, its caller here too).
 * Solves the launch velocity that carries a projectile from `from` to `to` under gravity 10518 (1/4096 units):
 * straight up when there is no horizontal distance, flat when the clamped elevation is zero, otherwise from the
 * tangent of the elevation angle. Fresh C from the disassembly; no SF1/SF2 source exists. Keys: MAX/MIN are the
 * GNU statement-expression forms (typeof temporaries), which give retail's compare direction and single MIN
 * evaluation; POS_PART is the branch-free v & -(v > 0) of collision_set_up_box.c; ang[2] is one memory-resident
 * pair (its address goes to the XZ-plane angle helper), so every ang[1] step stores; the FIXMul/sqrt chain is written
 * in both arms and gcc cross-jumps it, which leaves the stores in call delay slots and the r.y reload after the join.
 * The speed temporary t carries one documented register-variable hint ($3 / v1, emits no instructions): without it
 * global allocation inherits the speed parameter's a2 preference (7-instruction register-only diff); every other
 * spelling tried (in-place speed, ternary, reused negated angle) either keeps a2 or swaps s0/s1. Assembled with
 * maspsx --expand-div (retail divide trap checks), an existing authenticated setting. Field names are guesses.
 * Whole function rebuilds byte-exact. */

#define MAX(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a > _b ? _a : _b; })
#define POS_PART(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
#define MIN(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a < _b ? _a : _b; })

typedef struct { int32_t x, y, z, pad; } SfTrjVec;

void PhysicsCalculateInitialVelocityForTrajectory(SfTrjVec *from, SfTrjVec *to, int32_t speed, int32_t maxAngle,
                                                   SfTrjVec *out)
{
    extern void EGSMath_VectorModulus(SfTrjVec *v, int32_t *len);
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(SfTrjVec *v, int32_t *angle);
    extern int32_t SquareRoot12(int32_t v);
    extern int32_t rsin(int32_t a);
    extern int32_t rcos(int32_t a);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    SfTrjVec d;
    SfTrjVec p;
    SfTrjVec r;
    SfTrjVec n;
    SfTrjVec h;
    int32_t ang[2];
    int32_t tan;
    int32_t den;
    register int32_t t __asm__("$3");

    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    h = d;
    h.y = 0;
    EGSMath_VectorModulus(&h, &p.x);
    p.z = 0;
    p.y = d.y;
    if (p.x == 0) {
        r.x = 0;
        if (p.y > 0)
            r.y = SquareRoot12(p.y * 21036);
        else
            r.y = 0;
    } else {
        EGSGeometryINT_VectorGetAngleFromXZPlane(&d, &ang[0]);
        ang[0] = -ang[0];
        if (ang[0] > 0)
            t = speed * (0x400 - ang[0]) / 4096;
        else
            t = speed / 4;
        speed = POS_PART(t);
        ang[0] += POS_PART(speed);
        ang[0] = MAX(maxAngle, ang[0]);
        ang[0] = MAX(-0x3FF, MIN(0x3FF, ang[0]));
        if (ang[0] == 0) {
            r.y = 0;
            if (p.x * p.x <= 0x31D8C)
                r.x = SquareRoot12(p.x * -(p.x * 10518) / (p.y * 2));
            else
                r.x = SquareRoot12(-(p.x * 10518) / (p.y * 2) * p.x);
        } else {
            tan = EGSMathFIXDiv(rsin(ang[0]), rcos(ang[0]));
            den = ((p.y << 12) - p.x * tan) * 2;
            if (den >= 0)
                den = -1;
            if (p.x * p.x <= 0x31D8C) {
                ang[1] = p.x * -(p.x * 10518);
                ang[1] = EGSMathFIXDiv(ang[1], den);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                r.y = SquareRoot12(ang[1]);
            } else {
                ang[1] = -(p.x * 10518);
                ang[1] = EGSMathFIXDiv(ang[1], den);
                ang[1] = ang[1] * p.x;
                ang[1] = EGSMathFIXMul(ang[1], tan);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                r.y = SquareRoot12(ang[1]);
            }
            if (tan < 0)
                r.y = -r.y;
            r.x = EGSMathFIXDiv(r.y, tan);
        }
    }
    n = d;
    n.y = 0;
    GTEMath_VectorNormal((uint32_t *)&n, (uint32_t *)&n);
    out->x = EGSMathFIXMul(n.x, r.x);
    out->y = EGSMathFIXMul(n.y, r.x);
    out->z = EGSMathFIXMul(n.z, r.x);
    out->y = r.y;
}

/* SF3 unit: weapon_grenade_get_throw_point_for_targeted_gobj | WeaponGrenadeGetThrowPointForTargetedGobj */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_grenade_get_throw_point_for_targeted_gobj.c; names from the SF2 SYPHON.MAP. */

void WeaponGrenadeGetThrowPointForTargetedGobj(char *gobj, int *point)
{
    short *movement = *(short **)(gobj + 12);
    if (movement) {
        point[0] = movement[0x84];
        point[1] = movement[0x85];
        point[2] = movement[0x86];
    } else {
        int *frame = *(int **)(*(char **)(gobj + 8) + 12);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1];
    }
}

/* SF3 unit: weapon_determine_grenade_initial_velocity | WeaponDetermineGrenadeInitialVelocity */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80041688 (840 bytes). WeaponDetermineGrenadeInitialVelocity: SF2 prototype SYPHON.MAP name.
 * Computes the throw velocity of a grenade from the thrower's facing (or the target position when one is held),
 * via the trajectory helper at 0x80041190, with a random spread. Fresh C from the disassembly. Keys: the
 * EGSGeometry_AngleToVectorYX helper is a static inline (memset SVECTOR, copy, RotMatrixYXZ, m[2]/m[5]/m[8]) as in
 * egs_geometry_angle_to_vector_yx.c; the forward-vector stores are written in both OBJ_FLAG arms and gcc
 * cross-jumps them into one shared tail, which gives retail's stack reload; OBJ_FLAG is the macro of
 * target_calc_prob.c. Assembled with maspsx --expand-div (retail divide trap checks), an existing authenticated
 * setting. Field names are guesses. Whole function rebuilds byte-exact. */

#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })

typedef struct { int32_t x, y, z, pad; } SfGrnVec;
typedef struct { int16_t x, y, z, pad; } SfGrnSVec;

static inline void sfAngleToVectorYX(SfGrnVec *angles, SfGrnVec *vector)
{
    extern void RotMatrixYXZ(SfGrnSVec *r, int16_t *m);
    int16_t matrix[16];
    SfGrnSVec copy;
    SfGrnSVec rotation;

    memset(&rotation, 0, 8);
    rotation.x = angles->x;
    rotation.y = angles->y;
    rotation.z = angles->z;
    copy = rotation;
    RotMatrixYXZ(&copy, matrix);
    vector->x = matrix[2];
    vector->y = matrix[5];
    vector->z = matrix[8];
}

void WeaponDetermineGrenadeInitialVelocity(uint8_t *gobj, uint8_t *target, int32_t speed, int32_t spread,
                                           SfGrnVec *targetPos, SfGrnVec *from, SfGrnVec *out)
{
    extern int32_t ratan2(int32_t y, int32_t x);
    extern void func_80041610(uint8_t *target, SfGrnVec *out);
    extern int rand(void);
    extern void sfTrajectory(SfGrnVec *from, SfGrnVec *to, int32_t speed, int32_t angle, SfGrnVec *out) __asm__("sf_func_80041190");
    SfGrnVec dir;
    SfGrnVec ang;
    SfGrnVec tpos;
    SfGrnVec base;

    if (target == 0 && targetPos == 0) {
        int16_t *m;
        int32_t scale;

        if (OBJ_FLAG(gobj, 25)) {
            m = ***(int16_t ****)(*(uint8_t **)(gobj + 0x20) + 0xF8);
            dir.x = m[2];
            dir.y = m[5];
            dir.z = m[8];
            dir.y = -dir.y;
        } else {
            m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 0xC);
            dir.x = m[2];
            dir.y = m[5];
            dir.z = m[8];
            dir.y = -dir.y;
        }
        if (dir.y != 0) {
            dir.y = 0;
            GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        }
        ang.y = ratan2(dir.x, dir.z);
        speed /= 4;
        ang.x = -speed;
        ang.z = 0;
        sfAngleToVectorYX(&ang, &dir);
        scale = speed * 96 + 0x38000;
        out->x = EGSMathFIXMul(dir.x, scale);
        out->y = EGSMathFIXMul(dir.y, scale);
        out->z = EGSMathFIXMul(dir.z, scale);
        base = *(SfGrnVec *)(*(uint8_t **)(gobj + 0xC) + 0x20);
        out->x += base.x;
        out->y += base.y;
        out->z += base.z;
    } else {
        if (targetPos != 0) {
            tpos.x = targetPos->x;
            tpos.y = targetPos->y;
            tpos.z = targetPos->z;
        } else {
            func_80041610(target, &tpos);
            if (spread != 0) {
                tpos.x += rand() % spread - (spread >> 1);
                tpos.z += rand() % spread - (spread >> 1);
            }
        }
        sfTrajectory(from, &tpos, speed, -0x400, out);
    }
}
/* SF3 unit: i_weapon_get_grenade_from_owner | iWeaponGetGrenadeFromOwner */
#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_i_weapon_get_grenade_from_owner.c: SF3 player records are 0x594 bytes and the field is at +0xf4. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int iWeaponGetGrenadeFromOwner(char *owner)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern int npcFindGrenade(char *);
    if (owner == gPlayerInfo[0].gobj || owner == gPlayerInfo[1].gobj)
        return *(int *)(*(char **)(owner + 0x20) + 0x18);
    return npcFindGrenade(owner);
}

/* SF3 unit: weapon_start_throw_grenade | WeaponStartThrowGrenade */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_start_throw_grenade.c; names from the SF2 SYPHON.MAP. */

void WeaponStartThrowGrenade(int owner)
{
    extern unsigned char *iWeaponGetGrenadeFromOwner(int);
    unsigned char *grenade = iWeaponGetGrenadeFromOwner(owner);
    if (grenade) {
        grenade[0] = 0;
        grenade[1] = 255;
    }
}

/* SF3 unit: weapon_throw_grenade | WeaponThrowGrenade */
#include "sf3/recovered.h"

/* WeaponThrowGrenade: ported from SF2 main-a (SF3 has no level-8 exception). SF2 SYPHON.MAP name by position. Releases the owner's grenade: resets its movement by rotation, copies the
 * launch velocity, picks the flight mode (NPC throws use npcGetGrenadeDestination), starts
 * its animation and the iWeaponGrenadeCB timer and posts the throw messages. */
void WeaponThrowGrenade(uint8_t *owner, int rotation, int *velocity)
{
    typedef struct { int v[4]; } Vec4;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gCameraArray[];
    extern uint8_t *iWeaponGetGrenadeFromOwner(uint8_t *owner);
    extern void movementExecuteResetFunction_ByRotation(void *fn, uint8_t *gobj, int rotation, int flag);
    extern void MovementGobjReset(void);
    extern uint8_t npcGetGrenadeDestination(uint8_t *gobj, int *dest);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void EGSDisplayAddAnim(uint8_t *camera, int anim);
    extern void iWeaponGrenadeCB(uint8_t *gobj);
    uint8_t *grenade;
    int dest[4];
    int mode;

    grenade = iWeaponGetGrenadeFromOwner(owner);
    if (grenade == 0) {
        grenade[0] = 1;
        return;
    }
    movementExecuteResetFunction_ByRotation(MovementGobjReset, grenade, rotation, 0);
    *(Vec4 *)(*(uint8_t **)(grenade + 12) + 96) = *(Vec4 *)velocity;
    if (owner == gPlayerInfo[0] || owner == sf_gPlayer2Info) {
        mode = 5;
    } else if (npcGetGrenadeDestination(grenade, dest)) {
        mode = 2;
        *(int16_t *)(*(uint8_t **)(grenade + 12) + 262) = dest[1];
    } else {
        mode = 5;
    }
    *(*(uint8_t **)(grenade + 12) + 258) = mode;
    MovementAddGobj(grenade);
    grenade[1] = 0;
    EGSDisplayAddAnim(gCameraArray, *(int *)(grenade + 8));
    EGSDisplayQueueInterrupt((SfAddress)iWeaponGrenadeCB, 1, (uint32_t)grenade);
    grenade[0] = 0;
    SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(owner + 2) | 0xf0000, 0, 0, 0);
    if (owner != gPlayerInfo[0] && owner != sf_gPlayer2Info) {
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(owner + 2) | 0xc0000, 0, 0, 0);
    }
}


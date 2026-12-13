#include <stdint.h>

/* DamageGobjCAS2 (SF3 retail MAIN 0x8008BAE0, 4,576 bytes; SF2 0x800894A4). Name: SF2 SYPHON.MAP (disc8_1 prototype 0x80087DF0,
 * Damage family order iDamageShowParticle / DamageGobjCAS2 / DamageGobjCAS / DamageRadius). Applies one hit to a game object: works
 * out the attacker's weapon (weapon 18 hands the hit to iDamageTerrainType18 and stops), shows the bullet hole, switches the hit to
 * flak-jacket damage (kind 23) when armour absorbs it, posts the hit message or hands crossbow hits on, handles the -2 incapacitate
 * request (NPCIncapacitate / NPCKill push), shows the impact particle, finishes -2 objects, subtracts armour (multiplayer divisor from
 * the player's options record) and health; on a kill stops XA, posts the death messages, requests the death CAS action (random
 * 101..106 variant), DamageDeathCAS and the kill push (move mode 3 for model 93, else 5); otherwise plays the player hit song
 * (options-record song set from level 19 on), requests the hit/electrocute animation and calls the damaged callback; finally posts
 * message 12.
 * Ported to SF3 from the MIT SF2 claude-main src/recovered/sf2_claude_main_b_r3b.c (SF2 matcher B fresh C, written with the SF1
 * counterpart as a guide). SF3 deltas written as C: weapon 18 early hand-off, joystick weapon +228 / onFire +1408, weapon ids
 * (bullet hole 24/27/28/18, armour 15/12/28/29, flak 24/31/18), hit songs 27.. / 42.., the options index helper (record 0 below
 * level 29), level 2 (SF2 20) in the final message test. Plain file-scope types and externs (the SF2 asm-label aliases and the
 * duplicate helper-local views were dropped). */
typedef struct SfDg2Vec { int32_t x, y, z, pad; } SfDg2Vec;
typedef struct SfDg2Health { uint8_t pad00[6]; int16_t armor; int16_t hp; uint8_t pad0a[2]; int16_t pending; int16_t type; } SfDg2Health;
typedef struct SfDg2Move { uint8_t pad00[96]; SfDg2Vec velocity; SfDg2Vec impulse; uint8_t pad80[130]; uint8_t mode; } SfDg2Move;
typedef struct SfDg2Brain { int32_t flags0; int32_t flags4; } SfDg2Brain;
typedef struct SfDg2Joy { uint8_t pad00[228]; int32_t weapon; uint8_t pad0e8[1176]; uint8_t onFire; } SfDg2Joy;
typedef struct SfDg2Gobj {
    uint8_t pad00[2];
    int16_t id;
    uint8_t pad04[8];
    SfDg2Move *move;
    uint32_t *cas;
    uint8_t pad14[4];
    SfDg2Health *health;
    SfDg2Brain *brain;
    SfDg2Joy *joy;
    uint8_t pad24[2];
    uint8_t state;
} SfDg2Gobj;
typedef struct SfDg2Info { uint8_t pad00[36]; uint16_t flags; uint8_t pad26[4]; uint8_t kind; uint8_t pad2b[31]; int16_t model; } SfDg2Info;
typedef struct SfDg2Opts { unsigned int pad0 : 12; unsigned int hitSong : 1; unsigned int pad13 : 3; uint8_t armorDiv; uint8_t pad03; int32_t pad[16]; } SfDg2Opts;
typedef void (*SfDg2Callback)(int32_t id, int32_t by);

extern SfDg2Gobj **gGobjArray;
extern SfDg2Info *gameObjectsInfo;
extern SfDg2Gobj *gPlayerInfo;
extern SfDg2Gobj *sf_gPlayer2Info;
extern uint8_t gMultiPlayerFlag;
extern int32_t D_8012D9B8;
extern SfDg2Opts gGameOptionFlags[];
extern uint8_t gSuperAmmo;
extern uint8_t D_801223DC;
extern int16_t gSysInfo;
extern SfDg2Callback sf_damage_damaged_callback_word;
extern SfDg2Vec D_801227AC;
extern SfDg2Vec D_8010D674;
extern int rand(void);
extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
extern int32_t NPCDebugGetNoDamageFlag(void);
extern void iDamageGetDir(int32_t *pos, SfDg2Gobj *from, int32_t *dir);
extern void GTEMath_VectorNormal(SfDg2Vec *in, SfDg2Vec *out);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void NPCDamagedByPC(int32_t id);
extern void iDamageTerrainType18(int32_t from, int32_t *pos, int32_t arg);
extern void DamageShowObjectBulletHole(int32_t id, int32_t *pos, int32_t *normal);
extern void iDamageHandleCrossbowEffect(SfDg2Gobj *gobj, int32_t weapon, int32_t *kind);
extern void SysStopGobjXA(int32_t id);
extern void CASRequestAction(int32_t id, int32_t action);
extern void NPCIncapacitate(int32_t id);
extern int32_t NPCKill(int32_t id, int32_t from, SfDg2Vec *dir);
extern void DamageShowFlakJacketMsg(int32_t id);
extern void iDamageShowParticle(int32_t id, SfDg2Gobj *gobj, int32_t kind, int32_t *pos, int32_t *normal);
extern void NPCRadarRemove(int32_t id);
extern void iDamageDestroyedGobjChecks(SfDg2Gobj *gobj, int32_t by);
extern void DamageDeathCAS(int32_t id, int32_t type);
extern void SysPlaySong(int32_t type, int32_t song, SfDg2Gobj *gobj, int32_t *pos);
extern void AnimateGobjRequestHit(SfDg2Gobj *gobj, SfDg2Vec *dir, int32_t mode);
extern void AnimateGobjElectrocute(SfDg2Gobj *gobj);

static inline int32_t SfDg2BitTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    {
        int32_t word = index >> 5;
        uint32_t mask = 1 << (index & 0x1f);
        return bits[word] & mask;
    }
}

static inline uint8_t SfDg2Armored(SfDg2Gobj *o)
{
    int32_t r = 0;
    if (o == gPlayerInfo || o == sf_gPlayer2Info
        || (gameObjectsInfo[o->id].kind != 65 && (gameObjectsInfo[o->id].flags & 0x4000))) {
        r = 1;
    }
    return r;
}

/* Options record of a player: the first one outside the multiplayer levels. */
static inline int32_t SfDg2OptionsIndex(SfDg2Gobj *g)
{
    int32_t r = 0;
    if (gSysInfo >= 29) {
        if (g == gPlayerInfo) {
            r = 0;
        } else if (g == sf_gPlayer2Info) {
            r = 1;
        } else {
            r = -1;
        }
    }
    return r;
}

#define SF_DG2_IS_PLAYER_ID(i) ((i) == gPlayerInfo->id || (gMultiPlayerFlag && (i) == sf_gPlayer2Info->id))
#define SF_DG2_PLAYER_INDEX(g) ((g) == gPlayerInfo ? 0 : (g) == sf_gPlayer2Info ? 1 : -1)
void DamageGobjCAS2(int16_t id, int16_t from, int16_t by, int32_t amount, int32_t kind, int32_t aimed, int32_t *pos, int32_t *normal)
{
    SfDg2Vec dir;
    SfDg2Vec push;
    SfDg2Vec hitDir;
    SfDg2Gobj *gobj;
    SfDg2Health *health;
    int32_t type;
    uint8_t hurt;
    uint8_t isPlayer;
    int32_t weapon;
    int32_t armor;
    int32_t killed;
    int32_t action;
    int16_t hp;
    uint8_t live;
    SfDg2Callback cb;

    gobj = gGobjArray[id];
    /* FORCED (publisher r10): health and gobj->health are mixed below for the same record (reads through gobj->health, writes
     * through health); either form throughout is not exact. */
    health = gobj->health;
    type = health->type;
    hurt = 1;
    /* FORCED (publisher r10): '? 1 :' spelling of a boolean or; the plain || form is not exact. */
    isPlayer = gobj == gPlayerInfo ? 1 : gobj == sf_gPlayer2Info;
    if (SF_DG2_IS_PLAYER_ID(from) && gobj->state == 2) {
        NPCDamagedByPC(id);
    }
    if (from != -1 && (uint8_t)(gGobjArray[from]->state - 1) < 2) {
        SfDg2Gobj *s = gGobjArray[from];

        if (s == gPlayerInfo || s == sf_gPlayer2Info) {
            weapon = s->joy->weapon;
        } else {
            weapon = gameObjectsInfo[s->id].flags & 0x3f;
        }
    } else {
        weapon = 0;
    }
    if (weapon == 18) {
        iDamageTerrainType18(from, pos, 0);
        return;
    }
    if (aimed != 0 && weapon != 24 && weapon != 27 && weapon != 28 && weapon != 18) {
        DamageShowObjectBulletHole(id, pos, normal);
    }
    if ((gMultiPlayerFlag && isPlayer && gobj->health->armor != 0 && amount != 0x7FFF)
        || (((gobj->health->hp == 0x7FFF && gobj->state == 2 && type != 19)
             || (weapon != 15 && weapon != 12 && weapon != 28 && weapon != 29 && gobj->health->armor != 0
                 && (SfDg2Armored(gobj) || isPlayer)
                 && (amount < 0 || !(SF_DG2_IS_PLAYER_ID(from) && D_8012D9B8 != 0))))
            && (from != -1 || type == 77) && weapon != 24 && weapon != 31 && weapon != 18 && amount != 0x7FFF)) {
        kind = 23;
    } else if (gobj->state == 2 && SfDg2Armored(gobj) && type == 18) {
        gobj->health->armor = 0;
    }
    if ((uint8_t)(gobj->state - 1) >= 2) {
        iDamageHandleCrossbowEffect(gobj, weapon, &kind);
    } else {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x1F0000, 0, 0, 0);
    }
    if (amount == -2 && gobj->health->hp != amount) {
        if ((uint8_t)(gobj->state - 1) < 2 && gobj->health->hp > 0 && kind != 23) {
            SysStopGobjXA(gobj->id);
            gobj->health->hp = -2;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x110000, 0, 0, 0);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
            CASRequestAction(id, type);
            NPCIncapacitate(id);
            if (!isPlayer && NPCKill(id, from, &dir)) {
                push = dir;
                gobj->move->velocity.x = 0;
                gobj->move->velocity.y = 0;
                gobj->move->velocity.z = 0;
                gobj->move->impulse.x += push.x;
                gobj->move->impulse.y += push.y;
                gobj->move->impulse.z += push.z;
            }
        } else if (kind == 23) {
            if (SF_DG2_IS_PLAYER_ID(from)) {
                DamageShowFlakJacketMsg(id);
            }
        }
        return;
    }
    if (type != 77 && type != 19 && type != 82) {
        iDamageShowParticle(from, gobj, kind, pos, normal);
    }
    if (gobj->health->hp == -2 && amount != -2) {
        health->hp = -1;
        SysStopGobjXA(gobj->id);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0xD0000, 0, 0, 0);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
        NPCRadarRemove(gobj->id);
        iDamageDestroyedGobjChecks(gobj, by);
    }
    hp = gobj->health->hp;
    if (hp == -1 || hp == 0) {
        return;
    }
    if (hp == -2) {
        return;
    }
    live = hp != 0x7FFF;
    if (live) {
        if (amount < 0) {
            amount = -amount;
        }
        if (kind == 23) {
            armor = gobj->health->armor;
            if (SF_DG2_IS_PLAYER_ID(from)) {
                DamageShowFlakJacketMsg(id);
            }
            if (!SF_DG2_IS_PLAYER_ID(from) || !gSuperAmmo) {
                hurt = 0;
                if (gMultiPlayerFlag) {
                    armor -= amount * 100 / gGameOptionFlags[SF_DG2_PLAYER_INDEX(gobj)].armorDiv;
                } else {
                    armor -= amount;
                }
            }
            if (armor <= 0) {
                armor = 0;
                if (gobj->state == 2) {
                    gameObjectsInfo[gobj->id].flags &= ~0x4000;
                }
            }
            gobj->health->armor = armor;
        }
        if (hurt) {
            if (amount < gobj->health->hp && gobj->health->hp != 0x7FFF) {
                health->hp -= amount;
            } else if (NPCDebugGetNoDamageFlag() && isPlayer) {
                gobj->health->hp = 150;
            } else {
                health->hp = 0;
            }
        }        if (gobj->health->hp == 0) {
            if (gobj->brain == 0 || gobj->brain->flags4 >= 0) {
                SysStopGobjXA(gobj->id);
            }
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0xD0000, 0, 0, 0);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
            if (gobj->cas != 0) {
                killed = 0;
                if (!isPlayer) {
                    action = NPCKill(id, from, &dir);
                    if (action) {
                        type = action;
                        killed = 1;
                    }
                } else {
                    CASRequestAction(id, 14);
                    gobj->joy->onFire = 0;
                }
                if (!isPlayer && !killed && SfDg2BitTest(gobj->cas, 1)
                    && ((uint32_t)(type - 16) < 2 || type == 19) && rand() % 100 > 40) {
                    CASRequestAction(id, rand() % 6 + 101);
                } else {
                    CASRequestAction(id, type);
                }
                DamageDeathCAS(id, type);
                if ((killed || type == 18) && (uint8_t)(gobj->state - 1) < 2) {
                    if (killed) {
                        push = dir;
                        gobj->move->velocity.x = 0;
                        gobj->move->velocity.y = 0;
                        gobj->move->velocity.z = 0;
                    } else {
                        if (!isPlayer) {
                            if (gameObjectsInfo[id].model == 93) {
                                gobj->move->mode = 3;
                            } else {
                                gobj->move->mode = 5;
                            }
                        }
                        if (from != -1) {
                            iDamageGetDir(pos, gGobjArray[from], &dir.x);
                            dir.x = -dir.x;
                            dir.y = -dir.y;
                            dir.z = -dir.z;
                            dir.y = 0;
                            GTEMath_VectorNormal(&dir, &dir);
                            push.x = EGSMathFIXMul(dir.x, -0x18000);
                            push.y = EGSMathFIXMul(dir.y, -0x18000);
                            push.z = EGSMathFIXMul(dir.z, -0x18000);
                            push.y += 0x1C000;
                        } else {
                            iDamageGetDir(&D_801227AC.x, gobj, &dir.x);
                            dir.y = 0;
                            GTEMath_VectorNormal(&dir, &dir);
                            push.x = EGSMathFIXMul(dir.x, -0x18000);
                            push.y = EGSMathFIXMul(dir.y, -0x18000);
                            push.z = EGSMathFIXMul(dir.z, -0x18000);
                            push.y += 0x20000;
                        }
                    }
                    gobj->move->impulse.x += push.x;
                    gobj->move->impulse.y += push.y;
                    gobj->move->impulse.z += push.z;
                }
            } else {
                DamageDeathCAS(id, type);
            }
            iDamageDestroyedGobjChecks(gobj, by);
        } else {
            if ((uint8_t)(gobj->state - 1) < 2) {
                hitDir = D_8010D674;
                if (from != -1) {
                    iDamageGetDir(pos, gGobjArray[from], &hitDir.x);
                }
                if (isPlayer) {
                    if (!D_801223DC) {
                        if (gSysInfo >= 19 && gGameOptionFlags[SfDg2OptionsIndex(gobj)].hitSong) {
                            SysPlaySong(2, rand() % 5 + 42, gobj, 0);
                        } else {
                            SysPlaySong(1, rand() % 5 + 27, gobj, 0);
                        }
                        if (hitDir.x != 0 || hitDir.y != 0 || hitDir.z != 0) {
                            AnimateGobjRequestHit(gobj, &hitDir, 0);
                        } else {
                            AnimateGobjElectrocute(gobj);
                        }
                    }
                } else if (hitDir.x != 0 || hitDir.y != 0 || hitDir.z != 0) {
                    AnimateGobjRequestHit(gobj, &hitDir, 1);
                }
            }
            cb = sf_damage_damaged_callback_word;
            if (cb != 0) {
                cb(id, by);
            }
        }
    } else {
        gobj->health->pending = 0;
    }
    if (live || gobj->state == 13 || gSysInfo == 2) {
        SysPostMessage(12, 4, by, id, 0, 0, 0, 0);
    }
}
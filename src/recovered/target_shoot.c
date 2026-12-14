#include <stdint.h>


typedef struct TsVec { int32_t x, y, z, pad; } TsVec;
typedef struct TsTarget {
    int16_t id;
    uint8_t pad_02[60];
    int16_t value;
    uint8_t pad_40[2];
    int16_t victim;
    int16_t ref;
    uint8_t pad_46[2];
    int16_t fx;
    uint8_t pad_4a[18];
    TsVec hit;
    uint8_t pad_6c[16];
    TsVec normal;
} TsTarget;
typedef struct TsFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } TsFrame;
typedef struct TsWeapon {
    uint32_t w0a : 27;
    uint32_t kind : 3;
    uint32_t w0b : 2;
    uint32_t w4;
    int16_t h8;
    int16_t death_action;
    uint32_t w12a : 6;
    uint32_t near_damage : 10;
    uint32_t far_damage : 10;
    uint32_t w12b : 6;
    uint8_t pad_10[20];
} TsWeapon;
extern TsWeapon gWeaponInfo[];
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;
extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern uint8_t *gLevData2;
extern int32_t playerWeaponActionPending;
/* FORCED: second alias of playerWeaponActionPending for the last streak update - the two identical updates would be cross-jumped into one (retail keeps both) */
extern int32_t sfTsStreak2 __asm__("playerWeaponActionPending");
extern void AnimateGobjRequestShotRecoil(uint8_t *gobj, int32_t mode);
extern uint8_t TargetViewConeCheck(int16_t id, TsVec *me, TsVec *dir, int32_t range, int32_t angle, TsVec *at);
extern void CASRequestAction(int16_t id, int32_t action);
extern void DamageGOBJ(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(TsVec *a, TsVec *b, int32_t *out);
extern void DamageTerrainWithBulletHole(int16_t id, TsVec *at, TsVec *normal, TsVec *dir, int16_t fx);
extern void DamageTerrain(int16_t id, TsVec *at, TsVec *normal, TsVec *dir, int16_t fx);
extern int32_t NPCDoNoDamage(int16_t id);
extern uint8_t iTargetGobjGetRandomNearbyPoint(uint8_t *gobj, TsVec *eye, TsVec *point, TsVec *normal);
extern int32_t rand(void);

static inline int32_t TsGetWeapon(uint8_t *g)
{
    int32_t w;

    if (g == gPlayerInfo || g == gPlayer2Info)
        w = *(int32_t *)(*(uint8_t **)(g + 32) + 228);
    else
        w = *(uint16_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo + 36) & 0x3F;
    return w;
}

static inline int16_t TsR(int32_t d) { return d == 1022 ? -2 : d; }
/* FORCED: empty asm before r = -2 keeps the first site's near 1022 arm from cross-jumping into the far arm (retail keeps it) */
static inline int32_t TsDmgA(int16_t d)
{
    int32_t r;

    if (d == 1022) {
        __asm__("");
        r = -2;
    }
    else
        r = d;
    return r;
}

/* FORCED: second helper with TsR's meaning (TsR at the first site's far damage: not exact) */
static inline int32_t TsDmg(int16_t d)
{
    int32_t r;

    if (d == 1022)
        r = -2;
    else
        r = d;
    return r;
}

int32_t TargetShoot(uint8_t *gobj, uint8_t canHit)
{
    TsVec muzzle;
    TsVec me;
    TsVec tpos;
    TsVec dir;
    TsVec tdir;
    int32_t dist;
    uint8_t *t = 0;
    uint8_t visible = 1;
    TsTarget *target = *(TsTarget **)(gobj + 20);
    int16_t weapon;
    int32_t value = target->value;
    uint16_t fx;
    TsFrame *f;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info)
        AnimateGobjRequestShotRecoil(gobj, 0);
    else
        AnimateGobjRequestShotRecoil(gobj, 1);
    fx = target->fx;
    if (target->fx == 0) /* FORCED: re-read while fx holds it (no call between) */
        fx = gLevData2[19];
    weapon = TsGetWeapon(gobj);
    f = *(TsFrame **)(*(uint8_t **)(gobj + 8) + 12);
    dir.x = f->m[0][2];
    dir.y = f->m[1][2];
    dir.z = f->m[2][2];
    dir.y = -dir.y;
    me = **(TsVec **)(gobj + 12);
    if ((*(TsTarget **)(gobj + 20))->id >= 0) {
        t = gGobjArray[(*(TsTarget **)(gobj + 20))->id];
        f = *(TsFrame **)(*(uint8_t **)(t + 8) + 12);
        tpos.x = f->t[0];
        tpos.y = f->t[1];
        tpos.z = f->t[2];
        tpos.y = -tpos.y;
        f = *(TsFrame **)(*(uint8_t **)(t + 8) + 12); /* FORCED: re-derivation of the value f already holds */
        tdir.x = f->m[0][2];
        tdir.y = f->m[1][2];
        tdir.z = f->m[2][2];
        tdir.y = -tdir.y;
        if (gWeaponInfo[weapon].kind == 2)
            visible = TargetViewConeCheck(*(int16_t *)(gobj + 2), &me, &dir, 32000, 2048, &tpos);
    } else {
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    }
    if (target->ref >= 0) {
        DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->ref, TsR(gWeaponInfo[weapon].far_damage), 2194);
        if (gGobjArray[target->ref][38] == 15) {
          done: /* FORCED: shared zero-return label inside this block; every 'return 0' is 'goto done' (plain returns not exact) */
            return 0;
        }
    }
    if ((*(TsTarget **)(gobj + 20))->id < 0 || !visible) {
        int32_t dmg;
        int32_t victim;

        f = *(TsFrame **)(*(uint8_t **)(gobj + 8) + 12);
        muzzle.x = f->t[0];
        muzzle.y = f->t[1];
        muzzle.z = f->t[2];
        muzzle.y = -muzzle.y;
        EGSGeometry_GetFuzzyDistancePoint2Point(&muzzle, &target->hit, &dist);
        {
            int32_t w = weapon; /* FORCED: copy only to steer (weapon directly not exact; also at the second site) */

            if (dist < 961)
                dmg = TsDmgA(gWeaponInfo[w].near_damage);
            else
                dmg = TsDmg(gWeaponInfo[w].far_damage);
        }
        victim = target->victim;
        if (victim >= 0) {
            if (victim == *(int16_t *)(gPlayerInfo + 2))
                goto done;
            if (gMultiPlayerFlag && victim == *(int16_t *)(gPlayer2Info + 2))
                goto done;
            DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), victim, dmg, gWeaponInfo[weapon].death_action);
            goto done;
        }
        if (weapon != 24 && weapon != 27)
            DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
        else
            DamageTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
        if (gobj == gPlayerInfo || gobj == gPlayer2Info) {
            playerWeaponActionPending = playerWeaponActionPending > 0 ? -1 : playerWeaponActionPending - 1;
            goto done;
        }
        goto done;
    }
    if (gobj[38] == 2) {
        if (value >= 120 && !NPCDoNoDamage(*(int16_t *)(gobj + 2)))
            return value;
        value = 0;
    } else if (value >= 100 || weapon == 24 || weapon == 27) {
        return 100;
    }
    if (!canHit || value <= 0 || value < rand() % 100) {
        if (gobj[38] == 2) {
            uint8_t *vic = 0;

            if (target->victim >= 0)
                vic = gGobjArray[(*(TsTarget **)(gobj + 20))->victim];
            if (vic != 0 && !((uint32_t)(vic[38] - 1) < 2) && *(int16_t *)(*(uint8_t **)(vic + 24) + 8) > 0) {
                int32_t saved = target->id;

                target->id = -1;
                DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->victim, TsR(gWeaponInfo[weapon].far_damage), gWeaponInfo[weapon].death_action);
                target->id = saved;
                goto done;
            }
            if ((**(int32_t **)(gobj + 20) & 0x20000) && (target->id == *(int16_t *)(gPlayerInfo + 2) || (gMultiPlayerFlag && target->id == *(int16_t *)(gPlayer2Info + 2)))) {
                TsVec n;

                if (iTargetGobjGetRandomNearbyPoint(t, &me, &me, &n) != 1)
                    goto done;
                DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &me, &n, &n, (int16_t)fx);
                goto done;
            }
            if (vic == 0)
                DamageTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &target->normal, (int16_t)fx);
            goto done;
        }
        if (**(int32_t **)(gobj + 20) & 0x20000) {
            TsVec v;

            v.x = me.x - target->hit.x;
            v.y = me.y - target->hit.y;
            v.z = me.z - target->hit.z;
            target->hit.x += (v.x >> 4) + (rand() & 0xFF) - 127;
            target->hit.y += (v.y >> 4) + (rand() & 0xFF) - 127;
            target->hit.z += (v.z >> 4) + (rand() & 0xFF) - 127;
            DamageTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &v, (int16_t)fx);
        } else if (target->victim >= 0) {
            if (target->victim != *(int16_t *)(gPlayerInfo + 2) && !(gMultiPlayerFlag && target->victim == *(int16_t *)(gPlayer2Info + 2))) {
                f = *(TsFrame **)(*(uint8_t **)(gobj + 8) + 12);
                muzzle.x = f->t[0];
                muzzle.y = f->t[1];
                muzzle.z = f->t[2];
                muzzle.y = -muzzle.y;
                EGSGeometry_GetFuzzyDistancePoint2Point(&muzzle, &target->hit, &dist);
                {
                    int32_t w = weapon;
                    int32_t d;
                    int32_t damage;
                    int32_t ext;
                    /* FORCED: $2 hint on r, (int16_t) casts on the damage loads, the ext temporary and the empty asm use of d (iPlayerShoot A5 recipe) keep d out of damage's register */
                    register int32_t r __asm__("$2");

                    if (dist < 961) {
                        d = (int16_t)gWeaponInfo[w].near_damage;
                        if (d == 1022)
                            goto unhurt; /* FORCED: goto into the far arm's else to share r = -2 (not exact without) */
                        damage = d;
                    } else {
                        d = (int16_t)gWeaponInfo[w].far_damage;
                        if (d != 1022) {
                            r = d;
                        } else {
                        unhurt:
                            r = -2;
                        }
                        damage = r;
                    }
                    ext = (int16_t)damage;
                    __asm__ volatile ("" : : "r"(d));
                    DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->victim, ext, gWeaponInfo[weapon].death_action);
                }
            }
        } else {
            DamageTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &target->normal, (int16_t)fx);
        }
        sfTsStreak2 = sfTsStreak2 > 0 ? -1 : sfTsStreak2 - 1;
        goto done;
    }
    if (TsGetWeapon(gobj) == 12)
        DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
    playerWeaponActionPending = playerWeaponActionPending < 0 ? 1 : playerWeaponActionPending + 1;
    return value;
}
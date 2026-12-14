#include <stdint.h>


typedef struct SfSsVec { int32_t x, y, z, pad; } SfSsVec;
typedef struct SfSsHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSsVec normal; SfSsVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSsHit;
typedef struct SfSsWindow { SfSsVec normal; SfSsVec pos; uint8_t *owner; } SfSsWindow;
typedef struct SfSsSniper {
    uint8_t pad_00[12];
    int32_t bones_hit;
    int16_t extra[4];
    int16_t gobj_hit;
    int16_t box_hit;
    uint8_t pad_1c[96];
    uint8_t *windows[7];
    SfSsWindow records[7];
    uint32_t window_count;
} SfSsSniper;
typedef struct SfSsRay { uint16_t flags; uint16_t pad_02; SfSsVec normal; SfSsVec pos; int32_t pad_24; } SfSsRay;
typedef struct SfSsAim {
    uint32_t flags;
    uint8_t pad_04[68];
    int16_t material;
    int16_t pad_4a;
    SfSsVec hit_pos;
    uint8_t pad_5c[16];
    SfSsVec hit_normal;
    uint8_t pad_7c[16];
    SfSsHit last;
    uint8_t pad_dc[48];
    int32_t ray_count;
    SfSsRay rays[1];
} SfSsAim;
typedef struct SfSsWeapon {
    uint32_t w0a : 27;
    uint32_t kind : 3;
    uint32_t w0b : 2;
    uint32_t w4;
    int16_t h8;
    int16_t death_action;
    uint32_t accuracy : 6;
    uint32_t near_damage : 10;
    uint32_t far_damage : 10;
    uint32_t w12b : 6;
    uint8_t pad_10[20];
} SfSsWeapon;

extern SfSsWeapon gWeaponInfo[];
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;
extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern SfSsHit *losBlocker;
extern uint32_t mpOptionIndex_8012D738;
extern int32_t playerWeaponActionPending;
extern uint8_t *gLevData2;
extern void (*D_80122360)(int16_t id);
extern void AnimateGobjRequestShotRecoil(uint8_t *gobj, int32_t mode);
extern void DamageGOBJ(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action);
extern void ParticleGrenadeLauncher(int16_t id, SfSsVec *at);
extern void ParticleTearGasLauncher(int16_t id, SfSsVec *at);
extern void DamageExplosion(int16_t id, SfSsVec *at, uint8_t mode);
extern void DamageGasCloud(int16_t id, SfSsVec *at, uint8_t mode, int32_t weapon);
extern void ParticleHitWall(int32_t id, SfSsVec *at, SfSsVec *normal, int32_t color);
extern void NPCSound(int32_t kind, void *move, int32_t range, int32_t extra);
extern void NPCRecordPlayerSighting(uint8_t *npc);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(SfSsVec *a, SfSsVec *b, int32_t *out);
extern void DamageTerrainWithBulletHole(int16_t id, SfSsVec *at, SfSsVec *normal, SfSsVec *dir, int16_t fx);
extern void ParticleTracer(uint8_t *gobj, SfSsVec *at, int32_t mode);

static inline uint8_t SsIsObj(SfSsHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; }
static inline int32_t SsId(SfSsHit *h)
{
    int32_t id;

    if (h != 0 && (uint32_t)(h->kind - 1) < 2)
        id = *(uint16_t *)(h->owner + 20) & 0x3FF;
    else
        id = -1;
    return id;
}
static inline uint8_t SsFriendly(uint8_t *g)
{
    int32_t r = 0;
    uint8_t *info;

    if (g == gPlayerInfo || g == gPlayer2Info)
        r = 1;
    else {
        info = (uint8_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo);
        if (info[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000))
            r = 1;
    }
    return r;
}
/* FORCED: empty asm after r = -2 keeps jump.c from if-converting the 1022 arm, so jump2 cross-jumps the remap sites in retail's direction */
static inline int32_t SsDmg(int16_t d)
{
    int32_t r;

    if (d != 1022)
        r = d;
    else {
        r = -2;
        __asm__ volatile ("");
    }
    return r;
}
static inline int16_t SsDmgL(int32_t d)
{
    if (d == 1022)
        return -2;
    return d;
}

void SniperShoot(uint8_t *gobj)
{
    int32_t dmg = 0;
    int32_t win = -1;
    uint8_t *pi = *(uint8_t **)(gobj + 32);
    int32_t flag = 1;
    int32_t weapon = *(int32_t *)(pi + 228);
    SfSsAim *ai = *(SfSsAim **)(gobj + 20);
    SfSsVec from = **(SfSsVec **)(gobj + 12);
    SfSsSniper *sn = (SfSsSniper *)(pi + 536);
    SfSsVec dir;
    /* FORCED: one vector v reused for the negated surface normal and the distance target (separate vectors: frame slots shift, 11 words) */
    SfSsVec v;
    int32_t dist;
    uint8_t *rt;
    uint8_t head;
    uint32_t i;
    int32_t j;

    if (!(weapon == 31 || weapon == 32 || weapon == 29 || weapon == 30))
        AnimateGobjRequestShotRecoil(gobj, 0);
    else
        flag = 0;
    if (sn->window_count != 0) {
        for (i = 0; i < sn->window_count; i++) {
            uint8_t *w = sn->windows[i];

            if (w[38] == 15)
                win = i;
            else
                DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(w + 2), SsDmgL(gWeaponInfo[weapon].near_damage), 2194);
        }
    }
    dir.x = from.x - ai->hit_pos.x;
    dir.y = from.y - ai->hit_pos.y;
    dir.z = from.z - ai->hit_pos.z;
    for (j = 0; j < ai->ray_count; j++) {
        SfSsRay *ray = &ai->rays[j];

        if (ray->flags & 0x400)
            break;
        if (ray->flags & 1) {
            DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &ray->pos, &ray->normal, &dir, 21);
            if (ray->flags & 0x10) {
                v.x = -ray->normal.x;
                v.y = -ray->normal.y;
                v.z = -ray->normal.z;
                DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &ray->pos, &v, &dir, 21);
            }
        }
    }
    if (weapon == 24) {
        ParticleGrenadeLauncher(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (weapon == 27) {
        ParticleTearGasLauncher(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (!(ai->flags & 0x20000)) {
        if (weapon == 31) {
            DamageExplosion(*(int16_t *)(gobj + 2), &ai->hit_pos, 1);
            return;
        }
        if (weapon == 32) {
            DamageGasCloud(*(int16_t *)(gobj + 2), &ai->hit_pos, 1, 32);
            return;
        }
        if (win >= 0) {
            SfSsWindow *rec;

            ai->last.kind = 1;
            rec = &sn->records[win];
            ai->last.owner = rec->owner;
            ai->last.normal = rec->normal;
            ai->last.pos = rec->pos;
            losBlocker = &ai->last;
            ai->hit_normal = rec->normal;
            ai->hit_pos = rec->pos;
        }
        if (SsIsObj(&ai->last)) {
            int32_t action;
            SfSsSniper *s2;
            int32_t k;

            head = 0;
            rt = gGobjArray[SsId(&ai->last)];
            if ((uint32_t)(rt[38] - 1) < 2) {
                /* FORCED: a1 register hint on the bones-hit word (plain: 2 words) */
                register int32_t bh __asm__("a1") = sn->bones_hit;

                if (bh) {
                    if (*(int16_t *)(*(uint8_t **)(rt + 24) + 8) != 32767) {
                        if (D_80122360)
                            D_80122360(*(int16_t *)(rt + 2));
                        if (weapon == 28 && !(sn->bones_hit & 1) && !((sn->bones_hit & 0x6000) && SsFriendly(rt))) {
                            dmg = -2;
                        } else if (sn->bones_hit & 1) {
                            if (gMultiPlayerFlag && !(mpOptionIndex_8012D738 & 1)) {
                                dmg = SsDmg(gWeaponInfo[weapon].near_damage);
                            } else {
                                dmg = 32767;
                                head = 1;
                            }
                        } else if (sn->bones_hit & 0x6000) {
                            dmg = SsDmg(gWeaponInfo[weapon].near_damage);
                            if (SsFriendly(rt))
                                dmg = -dmg;
                            else if ((uint32_t)(weapon - 20) < 2)
                                dmg = 32767;
                        } else if (sn->bones_hit & 0x8000) {
                            dmg = 0;
                            ParticleHitWall(-1, &ai->hit_pos, &ai->hit_normal, 0xC0FFFF);
                        } else {
                            dmg = SsDmg(gWeaponInfo[weapon].far_damage);
                        }
                    } else {
                        dmg = -SsDmg(gWeaponInfo[weapon].near_damage);
                    }
                } else if (sn->box_hit >= 0) {
                    uint8_t *g = gGobjArray[sn->box_hit];

                    NPCSound(1, *(void **)(g + 12), 480, -1);
                    NPCRecordPlayerSighting(g);
                }
            } else {
                int32_t *f = (int32_t *)*(uint8_t **)(*(uint8_t **)(rt + 8) + 12);

                v.x = f[5];
                v.y = f[6];
                v.z = f[7];
                v.y = -v.y;
                EGSGeometry_GetFuzzyDistancePoint2Point(&from, &v, &dist);
                if (dist < 961)
                    dmg = SsDmg(gWeaponInfo[weapon].near_damage);
                else
                    dmg = SsDmg(gWeaponInfo[weapon].far_damage);
            }
            if (dmg == 0)
                return;
            action = head ? 89 : gWeaponInfo[weapon].death_action;
            s2 = (SfSsSniper *)(*(uint8_t **)(gobj + 32) + 536);
            if (gMultiPlayerFlag) {
                (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1380))[9]++;
                if (action == 89 && *(int16_t *)(*(uint8_t **)(rt + 24) + 14) != action)
                    (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1380))[7]++;
            }
            DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(rt + 2), dmg, action);
            for (k = 0; k < 4; k++) {
                if (s2->extra[k] >= 0) {
                    DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), s2->extra[k], 32767, action);
                    s2->extra[k] = -1;
                }
            }
            if (gobj[38] != 2)
                return;
            playerWeaponActionPending = playerWeaponActionPending < 0 ? 1 : playerWeaponActionPending + 1;
            return;
        }
        if (!flag)
            return;
        {
            SfSsVec d;

            d.x = from.x - ai->hit_pos.x;
            d.y = from.y - ai->hit_pos.y;
            d.z = from.z - ai->hit_pos.z;
            if (ai->material == 0)
                ai->material = gLevData2[19];
            DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &ai->hit_pos, &ai->hit_normal, &d, ai->material);
        }
    } else {
        /* FORCED: a0-a2 argument hints with an empty asm use keep the tracer arguments ahead of the material store (plain: 5 words) */
        register uint8_t *tg __asm__("a0") = gobj;
        register SfSsVec *tp __asm__("a1") = &ai->hit_pos;
        register int32_t tz __asm__("a2") = 0;

        __asm__ volatile ("" : : "r"(tg), "r"(tp), "r"(tz));
        ai->material = 25;
        ParticleTracer(tg, tp, tz);
    }
    playerWeaponActionPending = playerWeaponActionPending > 0 ? -1 : playerWeaponActionPending - 1;
}

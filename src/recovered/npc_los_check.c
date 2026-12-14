/* Adapted from the MIT SF2 team source src/recovered/sf2_npc_los_check.c.
 * FORCED: register hints for self and target, local aliases, scoped stack
 * temporaries, bit-test ordering, player pointer reuse and the original
 * SF_SCRATCHPAD_CALL1 for NPCLosUpdateOtherStuff. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

typedef struct {
    int32_t x, y, z, pad;
} LcV3;
typedef struct {
    int32_t x, y, z;
} LcT3;
typedef struct {
    int32_t x, y, z, w;
} LcV4;
typedef struct {
    int16_t m[3][3];
    int16_t pad;
    LcT3 t;
} LcMatrix;
typedef struct {
    uint8_t pad00[8];
    uint8_t b8;
    uint8_t pad09[2];
    uint8_t b11;
    LcMatrix *frame;
    uint8_t pad10[6];
    uint8_t sort;
    uint8_t pad17;
    LcMatrix **frames;
} LcModel;
typedef struct {
    uint8_t pad00[264];
    int16_t x, y, z;
} LcMove;
typedef struct {
    union {
        uint32_t w;
        struct {
            int16_t id;
            uint32_t pad16 : 1, b17 : 1, pad18 : 2, b20 : 1, b21 : 1, b22 : 1, pad23 : 9;
        } b;
    } w0;
    uint8_t pad04[60];
    int16_t h40, h42, h44, h46, h48, pad4a;
    LcV4 aim, v5c, v6c, v7c;
    uint8_t pad8c[112];
    LcV3 direction;
} LcTarget;
typedef struct {
    uint8_t pad00[8];
    int16_t hp;
} LcHealth;
typedef struct {
    uint8_t pad00[36];
    uint32_t w24;
    uint8_t pad28[4];
    int16_t h2c;
    uint8_t pad2e[9];
    uint8_t b37;
} LcAi;
typedef union {
    uint32_t w;
    struct {
        uint32_t pad0 : 21, b21 : 1, pad22 : 10;
    } b;
} LcNpcWord;
typedef struct {
    LcNpcWord f0;
    LcNpcWord f4;
    LcAi *ai;
    uint32_t w0c;
} LcNpc;
typedef struct {
    LcMatrix *frame;
    uint8_t pad04[152];
    LcModel *model;
    uint8_t pad0a0[256];
    int16_t h1a0, h1a2;
} LcCamera;
typedef struct {
    LcCamera *camera;
    uint8_t pad04[304];
    int32_t w134;
} LcCtl;
typedef struct {
    uint8_t pad000[228];
    int32_t mode;
    uint8_t pade8[16];
    LcCtl *ctl;
    uint8_t pad0fc[288];
    int32_t w21c;
    uint8_t pad220[864];
    uint8_t b580;
} LcInfo;
typedef struct LcObj {
    int16_t pad00, id;
    uint32_t pad04;
    LcModel *model;
    LcMove *move;
    uint8_t *bits;
    LcTarget *target;
    LcHealth *health;
    LcNpc *npc;
    LcInfo *info;
    uint16_t pad24;
    uint8_t state;
} LcObj;
typedef struct {
    LcObj *obj;
    uint8_t pad004[244];
    LcCtl *ctl;
    uint8_t pad0fc[1176];
} LcPlayer;
typedef struct {
    uint8_t pad00[20];
    uint16_t id;
} LcOwner;
typedef struct {
    uint32_t pad00;
    uint32_t dist;
    int32_t type;
    uint32_t pad0c;
    LcV4 normal;
    LcV4 point;
    uint8_t pad30[24];
    LcOwner *owner;
    int32_t *mat;
} LcHit;
typedef struct {
    LcV3 *from;
    LcV3 *to;
    int32_t unk08;
    int32_t gobj;
    int32_t pad10, pad14, pad18;
    uint8_t *hit;
    int32_t unk20, unk24, unk28, unk2C, unk30;
} LcP2P;
typedef struct {
    int16_t *p;
    uint8_t type;
    uint8_t pad05[15];
} LcWin;
typedef struct {
    LcV3 *from;
    int32_t pad04;
    LcObj *unk08;
    int32_t unk0C;
    LcV3 *dir;
    int32_t pad14;
    int32_t length;
    uint8_t *hit;
    LcV4 *point;
    LcV4 *normal;
    int32_t unk28;
    uint8_t *hitWindow;
    LcWin *window;
} LcRay;
typedef struct {
    uint8_t pad00[36];
    uint16_t mode;
    uint8_t pad26[4];
    uint8_t b2a;
    uint8_t pad2b[33];
} LcGameObjInfo;
typedef struct {
    uint8_t pad00[44];
    uint8_t b2c;
} LcLevData;
typedef struct {
    int32_t x, y, z, flag;
} LcLosOverride;
extern LcPlayer gPlayerInfo[];
/* FORCED: recovered.h declares these globals with different types. */
extern LcObj **lc_gGobjArray __asm__("gGobjArray");
extern LcGameObjInfo *lc_gameObjectsInfo __asm__("gameObjectsInfo");
extern LcHit *losHitsSorted[];
extern uint32_t losSortedCount;
extern int32_t gLevelGameObjCount;
extern LcLevData *gLevData2;
extern LcLosOverride mLosOverride;
extern int16_t D_801225B0, D_80122604;
extern uint8_t D_80122624, D_80122595, D_801225D0, D_80121EFC;
extern int32_t D_80121EBC, npcVisibilityDistance;
extern int32_t npcGetActive(int32_t, int32_t);
extern void NPCDeactivateGenerated(LcObj *);
extern void _LOSPoint2Point(LcP2P *);
extern void _LOSPointAlongDirection(LcRay *);
extern int32_t NPCProcessLos(int32_t, int32_t, int32_t);
extern int32_t GetSortOrder(void);
extern void NPCSetLOSFirstSeen(LcObj *, int32_t);
extern int32_t HMDLOSLoop(LcModel *);
extern void npcRequestKneel(LcObj *);
extern void npcRequestKneelRelease(LcObj *);
extern void NPCLosUpdateOtherStuff(int32_t);
extern void SysPlaySong(int32_t, int32_t, LcObj *, int32_t);
extern void NPCDoShootingSchedule(void);
static inline int32_t lcHitId(LcHit *h)
{
    return (h != 0 && (h->type == 1 || h->type == 2)) ? h->owner->id & 0x3FF : -1;
}
static inline int32_t lcTestBit(uint8_t *p, int32_t n)
{
    uint32_t *b;
    if ((uint32_t)p & 3) {
        n += ((uint32_t)p & 3) * 8;
        p = (uint8_t *)((uint32_t)p & ~3);
    }
    b = (uint32_t *)p;
    { /* FORCED: separate word, shift and mask temporaries for scheduling. */
        int32_t w = n >> 5;
        int32_t s = n & 31;
        int32_t m = 1 << s;
        return b[w] & m;
    }
}
static inline void lcPos(LcV3 *v, LcMatrix *f)
{
    v->x = f->t.x;
    v->y = f->t.y;
    v->z = f->t.z;
}
static inline void lcDir(LcV3 *v, LcMatrix *f)
{
    v->x = f->m[0][2];
    v->y = f->m[1][2];
    v->z = f->m[2][2];
}
static inline void lcSPos(LcV3 *v, LcMove *m)
{
    v->x = m->x;
    v->y = m->y;
    v->z = m->z;
}
extern void LOSCopySortedHits(LcTarget *);
void NPCLosCheck(void)
{

    LcV3 dir;
    LcV3 from;
    LcV3 a;
    LcV3 b;
    int32_t done;
    int32_t tries;
    int32_t saveA;
    int32_t saveB;
    int32_t pid;
    int32_t id;
    int32_t isPlayer;
    int32_t hid;
    LcObj *player;
    LcObj *obj;

    register LcObj *self asm("$18");
    register LcTarget *target asm("$19");
    LcHit *last;
    LcHit *wlast;
    LcHit *first;
    uint32_t n;
    uint8_t hit136;
    extern int16_t sf3_level_index;

    done = 0;
    tries = 2;
    saveA = 0;
    saveB = 0;
    pid = gPlayerInfo[0].obj->id;
    if (gExeTick < 5)
        return;
    D_80121EFC = 1;
    if (D_80122624) {
        saveA = D_801225B0;
        D_801225B0 = -1;
        saveB = D_80122604;
        D_80122604 = 99;
    }

    do {
        npcGetActive(D_80122604, -1);
        id = npcGetActive(-1, 5);
        if (id < 0) {
            if (--tries == 0) {
                D_80122604 = npcGetActive(-1, -1);
                break;
            }
            if (++D_801225B0 >= 2) {
                D_801225B0 = -1;
                if (gMultiPlayerFlag)
                    D_80121EBC = !D_80121EBC;
            }
            if (gMultiPlayerFlag) {
                if (!D_80121EBC)
                    pid = gPlayerInfo[1].obj->id;
            } else
                D_80121EBC = 0;
            if ((id != gPlayerInfo[0].obj->id && !(gMultiPlayerFlag && id == gPlayerInfo[1].obj->id)) ||
                D_801225B0 == 0) {
                id = gPlayerInfo[D_80121EBC].obj->id;
                if (D_801225B0 <= 0)
                    npcGetActive(0, -1);
            } else {
                npcGetActive(0, -1);
                id = npcGetActive(-1, 5);
                if (id < 0) {
                    npcGetActive(0, -1);
                    break;
                }
            }
        }
        D_80122604 = npcGetActive(-1, -1);
        player = lc_gGobjArray[pid];
        if (player->info->b580 && player->target->w0.b.id >= 0 &&
            player->target->w0.b.id != player->target->h40) {
            id = pid;
            D_801225B0 = 0;
        }
        if (id != gPlayerInfo[0].obj->id) {
            if (gMultiPlayerFlag)
                isPlayer = id == gPlayerInfo[1].obj->id;
            else
                isPlayer = 0;
        } else
            isPlayer = 1;
        if (!gMultiPlayerFlag && isPlayer && player->info->w21c)
            continue;
        obj = lc_gGobjArray[id];
        if (!gMultiPlayerFlag &&
            !(uint8_t)EGSDisplayGetAnimSector((const uint8_t *)gPlayerInfo[0].ctl->camera,
                                              (const uint8_t *)obj->model) &&
            obj->npc && !(obj->npc->f4.w & 0x400)) {
            obj->target->w0.b.b17 = 0;
            obj->target->w0.b.b20 = 0;
            obj->target->w0.b.b21 = 0;
            obj->target->h48 = 25;
            obj->npc->f4.b.b21 = 0;
            if (!(obj->npc->f0.w & 4))
                continue;
            if (obj->npc->ai->b37 > 80 && sf3_level_index != 20) {
                NPCDeactivateGenerated(obj);
                continue;
            }
            if (D_801225B0 == 0)
                break;
            continue;
        }
        if (done)
            break;
        if (D_801225B0 < 0) {
            {
                LcP2P p2p;

                obj = lc_gGobjArray[id];
                if (gMultiPlayerFlag) {
                    pid = gPlayerInfo[(D_80122595 & 3) >> 1].obj->id;
                    D_80122595++;
                    player = lc_gGobjArray[pid];
                }
                lcSPos(&b, obj->move);
                b.y += 32;
                lcPos(&a, player->info->ctl->camera->frame);
                a.y = -a.y;
                if (!(obj->model->b11 & 0x20) && obj != player)
                    a.y -= 134;
                p2p.from = &a;
                p2p.to = &b;
                p2p.unk08 = 666;
                p2p.gobj = player->info->ctl->camera->h1a0;
                p2p.hit = &hit136;
                p2p.unk20 = 0;
                p2p.unk24 = 0;
                p2p.unk28 = 0;
                p2p.unk2C = 0;
                p2p.unk30 = 0;
                _LOSPoint2Point(&p2p);
                hit136 = NPCProcessLos(666, obj->id, 0);
                obj->target->w0.b.b21 = hit136;
                done = 1;
                if (obj->model == player->info->ctl->camera->model)
                    player->info->ctl->camera->h1a2 = GetSortOrder();
                else
                    obj->model->sort = GetSortOrder();
                if (hit136 == 0 && losHitsSorted[0]->dist < 128) {
                    if (obj->health->hp < 0)
                        obj->model->b11 &= ~0x20;
                } else {
                    if (!(obj->target->w0.w & 0x80000) && hit136 && !isPlayer && (obj->model->b8 & 0x40) &&
                        obj->health->hp > 0 && player->info->ctl->w134 != 17 &&
                        NPCProcessLos(666, obj->id, 1))
                        NPCSetLOSFirstSeen(obj, 1);
                    if (obj->health->hp <= 0)
                        obj->model->b11 |= 0x20;
                }
            }
        }
        if (D_801225B0 > 0) {
            {
                LcV3 c;
                LcV3 d;
                LcP2P p2p;
                uint8_t hit200;
                int32_t tid;
                int32_t cnt;
                uint32_t i;

                obj = lc_gGobjArray[id];
                tid = obj->target->w0.b.id;
                if (tid < 0 && !gMultiPlayerFlag)
                    continue;
                if (!gMultiPlayerFlag)
                    obj = lc_gGobjArray[tid];
                if (obj->state != 1 && obj->state != 2)
                    continue;
                lcPos(&d, obj->model->frames[0]);
                d.y = -d.y - 8;
                if (gMultiPlayerFlag) {
                    /* FORCED: reuse self for the other player in s2. */
                    self = gPlayerInfo[0].obj;
                    if (obj == self)
                        self = gPlayerInfo[1].obj;
                    lcPos(&c, self->info->ctl->camera->frame);
                    c.y = -c.y;
                } else {
                    lcPos(&c, player->info->ctl->camera->frame);
                    c.y = -c.y;
                }
                p2p.from = &c;
                p2p.to = &d;
                p2p.unk08 = 0;
                p2p.gobj = 0;
                p2p.hit = &hit200;
                p2p.unk20 = 0;
                p2p.unk24 = 0;
                p2p.unk28 = 0;
                p2p.unk2C = 0;
                p2p.unk30 = 0;
                _LOSPoint2Point(&p2p);
                done = 1;
                if (!hit200) {
                    cnt = 0;
                    for (i = 0; i < losSortedCount; i++) {
                        LcHit *h = losHitsSorted[i];

                        if (h->type != 2) {
                            hid = lcHitId(h);
                            if (hid < 0)
                                break;
                            if ((lc_gGobjArray[hid]->state == 1 || lc_gGobjArray[hid]->state == 2) &&
                                hid == obj->id) {
                                hit200 = 1;
                                break;
                            }
                            obj->target->h46 = hid;
                            cnt++;
                        }
                    }
                    if (cnt != 1)
                        obj->target->h46 = -1;
                }
                obj->target->w0.b.b22 = hit200;
                if (!(obj->target->w0.w & 0x80000) && hit200 && (obj->model->b8 & 0x40) &&
                    obj->health->hp > 0 &&
                    !(obj->id == gPlayerInfo[0].obj->id ||
                      (gMultiPlayerFlag && obj->id == gPlayerInfo[1].obj->id)) &&
                    player->info->ctl->w134 != 17)
                    NPCSetLOSFirstSeen(obj, 1);
            }
        } else if (D_801225B0 == 0) {
            uint8_t hit201;
            uint8_t hitWindow;
            int32_t forced;
            LcWin win;

            self = lc_gGobjArray[id];
            last = 0;
            forced = 0;
            hitWindow = 0;
            hit201 = 0;
            if (self->health->hp <= 0 && self->npc && !(self->npc->ai->w24 & 0x1F0000))
                continue;
            target = self->target;
            if (!isPlayer) {
                self->npc->f0.b.b21 ^= 1;
                if (self->target->w0.b.id != gPlayerInfo[0].obj->id &&
                    !(gMultiPlayerFlag && self->target->w0.b.id == gPlayerInfo[1].obj->id) &&
                    id != player->target->w0.b.id && (self->npc->f0.w & 0x200000))
                    forced = 1;
            }
            if (forced) {
                {
                    LcRay ray;

                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y - 8;
                    lcPos(&dir, player->model->frames[0]);
                    dir.y = -dir.y - 8;
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.unk08 = 0;
                    ray.unk0C = 0;
                    ray.hit = &hit201;
                    ray.point = 0;
                    ray.normal = 0;
                    ray.unk28 = 0;
                    ray.hitWindow = 0;
                    ray.window = 0;
                    _LOSPointAlongDirection(&ray);
                    if (!hit201)
                        hit201 = NPCProcessLos(id, pid, 1);
                    if (!(target->w0.w & 0x80000) && hit201 && !isPlayer && (self->model->b8 & 0x40) &&
                        self->health->hp > 0)
                        NPCSetLOSFirstSeen(self, 1);
                    target->w0.b.b20 = hit201;
                    done = 1;
                }
            } else if (!isPlayer && !(self->target->w0.w & 0x80000) && (self->npc->f0.w & 0x200000) &&
                       self->health->hp > 0) {
                LcV3 c;
                LcV3 e;

                lcPos(&e, self->model->frames[0]);
                e.y = -e.y - 8;
                lcPos(&c, player->info->ctl->camera->frame);
                c.y = -c.y;
                {
                    LcP2P p2p;
                    uint8_t hit264;

                    p2p.from = &c;
                    p2p.to = &e;
                    p2p.unk08 = 0;
                    p2p.gobj = (int32_t)self;
                    p2p.hit = &hit264;
                    p2p.unk20 = 0;
                    p2p.unk24 = 0;
                    p2p.unk28 = 0;
                    p2p.unk2C = 0;
                    p2p.unk30 = 0;
                    _LOSPoint2Point(&p2p);
                    done = 1;
                    if (!(self->target->w0.w & 0x80000) && hit264 && (self->model->b8 & 0x40) &&
                        player->info->ctl->w134 != 17)
                        NPCSetLOSFirstSeen(self, 1);
                }
            } else if (!isPlayer && (self->npc->f4.w & 0x20) && self->npc->ai->h2c != -1) {
                {
                    LcRay ray;
                    int32_t dist;

                    obj = lc_gGobjArray[self->npc->ai->h2c & 0x7FFF];
                    self->npc->f4.w &= ~0x20;
                    if (obj->npc && !(obj->npc->f0.w & 0x80))
                        continue;
                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y - 8;
                    if ((obj->state == 1 || obj->state == 2) && obj->model->frames) {
                        lcPos(&dir, obj->model->frames[0]);
                        dir.y = -dir.y - 8;
                    } else {
                        lcPos(&dir, obj->model->frame);
                        dir.y = -dir.y;
                    }
                    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&from, (int32_t *)&dir, &dist);
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.hit = &hit201;
                    ray.unk08 = 0;
                    ray.unk0C = 0;
                    ray.point = 0;
                    ray.normal = 0;
                    ray.unk28 = 0;
                    ray.hitWindow = 0;
                    ray.window = 0;
                    _LOSPointAlongDirection(&ray);
                    if ((hit201 || (hit201 = NPCProcessLos(id, obj->id, 1)) != 0) &&
                        dist < npcVisibilityDistance - 160) {
                        if (!(obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) || gLevData2->b2c ||
                            (self->npc->f4.w & 0x1000))
                            self->npc->ai->h2c |= 0x8000;
                    }
                    done = 1;
                }
            } else {
                int32_t tid = self->target->w0.b.id;

                if (tid >= 0 && (obj = lc_gGobjArray[tid]) != 0 && self->model->frames &&
                    (!gMultiPlayerFlag || (self->target->w0.w & 0x800000))) {
                    if ((obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) && mLosOverride.flag >= 0 &&
                        (!self->npc || (self->npc->w0c & 0x30) || mLosOverride.flag > 0)) {
                        dir.x = mLosOverride.x;
                        dir.y = mLosOverride.y;
                        dir.z = mLosOverride.z;
                    } else if ((obj->state == 1 || obj->state == 2) && obj->model->frames) {
                        lcPos(&dir, obj->model->frames[0]);
                        dir.y = -dir.y - 8;
                    } else {
                        lcPos(&dir, obj->model->frame);
                        dir.y = -dir.y;
                    }
                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y;
                    if (self->npc)
                        self->npc->f4.w |= 0x20;
                    if (self->npc && !(self->npc->f4.w & 1))
                        from.y -= 8;
                    else
                        from.y += 8;
                    done = 1;
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                }
                if (!done) {
                    done = 1;
                    if (self->state == 1 || self->state == 2) {
                        lcPos(&from, self->model->frames[0]);
                        from.y = -from.y - 8;
                        if (isPlayer && lcTestBit(self->bits, 25)) {
                            lcDir(&dir, player->info->ctl->camera->frame);
                            dir.y = 0;
                        } else if (lcTestBit(self->bits, 8) && lcTestBit(self->bits, 5) &&
                                   !(((uint32_t *)self->bits)[2] & 0x20) && !lcTestBit(self->bits, 24)) {
                            int16_t m[3][3];
                            LcMatrix *f = self->model->frames[8];

                            m[0][0] = f->m[0][0];
                            m[0][1] = -f->m[0][1];
                            m[0][2] = f->m[0][2];
                            m[1][0] = -f->m[1][0];
                            m[1][1] = f->m[1][1];
                            m[1][2] = -f->m[1][2];
                            m[2][0] = f->m[2][0];
                            m[2][1] = -f->m[2][1];
                            m[2][2] = f->m[2][2];
                            dir.x = m[0][1];
                            dir.y = m[1][1];
                            dir.z = m[2][1];
                            dir.x = -dir.x;
                            dir.y = -dir.y;
                            dir.z = -dir.z;
                        } else {
                            lcDir(&dir, self->model->frame);
                            dir.y = -dir.y;
                        }
                    } else {
                        lcPos(&from, self->model->frame);
                        from.y = -from.y;
                        lcDir(&dir, self->model->frame);
                        dir.y = -dir.y;
                    }
                }
                target->direction = dir;
                {
                    LcRay ray;

                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.hit = &hit201;
                    ray.point = &target->aim;
                    ray.normal = &target->v6c;
                    ray.hitWindow = &hitWindow;
                    ray.unk08 = self;
                    ray.unk0C = 0;
                    ray.unk28 = 0;
                    ray.window = &win;
                    _LOSPointAlongDirection(&ray);
                }
                LOSCopySortedHits(target);
                first = 0;
                wlast = 0;
                hit201 = 0;
                for (n = 0; n < losSortedCount; n++) {
                    LcHit *h = losHitsSorted[n];

                    hid = lcHitId(h);
                    if (obj != 0 && hid == obj->id) {
                        last = h;
                        target->aim = last->point;
                        target->v6c = last->normal;
                        hit201 = 1;
                        last = 0;
                        for (n++; n < losSortedCount; n++) {
                            int32_t k;

                            last = losHitsSorted[n];
                            k = lcHitId(last);
                            if (k < 0 || lc_gGobjArray[k]->state != 2 || lc_gGobjArray[k]->health->hp < 0)
                                break;
                            last = 0;
                        }
                        break;
                    }
                    if (h->type == 2) {
                        if (hid >= 0 && lc_gameObjectsInfo[hid].b2a == 41)
                            wlast = h;
                        continue;
                    }
                    if (hid == id)
                        continue;
                    last = h;
                    if (hid >= 0) {
                        if (lc_gGobjArray[hid]->state == 2 && !HMDLOSLoop(lc_gGobjArray[hid]->model))
                            continue;
                    stop_hit:
                        hit201 = 0;
                        break;
                    } else {
                        int32_t mode;
                        if (self == gPlayerInfo[0].obj || self == gPlayerInfo[1].obj)
                            mode = self->info->mode;
                        else
                            mode = lc_gameObjectsInfo[self->id].mode & 63;
                        if (mode != 12)
                            goto stop_hit;
                        if (!first)
                            first = last;
                    }
                }
                if (wlast)
                    last = wlast;
                if (first)
                    last = first;
                if (last && (last->type != -1 || first)) {
                    target->v5c = last->point;
                    target->v7c = last->normal;
                    target->h48 = (*last->mat >> 16) & 0x1F;
                    hid = (last->type == 1 || last->type == 2) ? last->owner->id & 0x3FF : -1;
                    if (hid >= 0 && hid < gLevelGameObjCount)
                        target->h42 = hid;
                    else
                        target->h42 = -1;
                } else {
                    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
                    target->v7c.x = dir.x;
                    target->v7c.y = dir.y;
                    target->v7c.z = dir.z;
                    target->v5c.x = from.x + dir.x;
                    target->v5c.y = from.y + dir.y;
                    target->v5c.z = from.z + dir.z;
                    target->h42 = -1;
                    /* Retail reads address 8 on PS1 when there is no last hit. */
                    target->h48 = *(int32_t *)((uintptr_t)last + 8) == -1 ? 26 : 25;
                }
                if (obj && (obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) &&
                    mLosOverride.flag >= 0 &&
                    (!self->npc || (self->npc->w0c & 0x30) || mLosOverride.flag > 0) && !hit201) {
                    if (!losSortedCount)
                        hit201 = 1;
                    else {
                        int32_t dist;

                        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&from, (int32_t *)&target->v5c,
                                                                &dist);
                        if (!isPlayer &&
                            dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < last->dist * last->dist)
                            hit201 = 1;
                    }
                }
                target->w0.b.b17 = hit201;
                target->h40 = obj ? obj->id : -1;
                target->h44 = (hitWindow && win.type == 2) ? win.p[1] : -1;
                if (obj && (obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj)) {
                    if (!(self->target->w0.w & 0x80000) && hit201 && (self->model->b8 & 0x40) &&
                        self->health->hp > 0 && !isPlayer)
                        NPCSetLOSFirstSeen(self, 1);
                    if (!hit201)
                        hit201 = NPCProcessLos(id, pid, 1);
                    target->w0.b.b20 = hit201;
                } else if (isPlayer) {
                    if (hit201 && target->h42 >= 0) {
                        LcObj *seen = lc_gGobjArray[target->h42];

                        if (seen->state == 2) {
                            if (obj && (obj->npc->w0c & 0x30))
                                npcRequestKneel(obj);
                            if (seen->npc->w0c & 0x30)
                                npcRequestKneelRelease(seen);
                        }
                    }
                    if (obj) {
                        if (!hit201)
                            hit201 = NPCProcessLos(pid, id, 1);
                        obj->target->w0.b.b20 = hit201;
                    }
                }
            }
        }
    } while (!done);
    if (id < 0)
        id = pid;
    /* NPCLosUpdateOtherStuff runs on the scratchpad stack */
    SF_SCRATCHPAD_CALL1(NPCLosUpdateOtherStuff, id);
    if (D_801225D0) {
        SysPlaySong(0, 9, lc_gGobjArray[id], 0);
        D_801225D0 = 0;
    }
    NPCDoShootingSchedule();
    if (D_80122624) {
        D_801225B0 = saveA;
        D_80122604 = saveB;
        D_80122624 = 0;
    }
    D_80121EFC = 0;
}

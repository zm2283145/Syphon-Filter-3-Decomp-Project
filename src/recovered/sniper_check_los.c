#include <stdint.h>

/* SniperCheckLOS (SF3 0x8004AC88): SF2 SniperCheckLOS (SF2 0x80049940, claude/sf2 round 29) adapted to SF3.
 * SF3 changes: player block offsets +24 (camera +248, hits weapon +228, weapon +540, sniper block +536, marker strings
 * +1416/+1420/+1424, scope window records +636/+640); the cast direction is kept in the aim block (+252); after
 * SniperCheckHits the sorted LOS hits are copied (LOSCopySortedHits) and the aim test point (+236) is taken from
 * losTestHit or the hit position. Field and helper names are authored. */
typedef struct SfSlVec { int32_t x, y, z, pad; } SfSlVec;
typedef struct SfSlHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSlVec normal; SfSlVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSlHit;
static inline uint8_t SlIsObj(SfSlHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; }
static inline int32_t SlId(SfSlHit *h) { int32_t id; if (h != 0 && (uint32_t)(h->kind - 1) < 2) id = *(uint16_t *)(h->owner + 20) & 0x3FF; else id = -1; return id; }

typedef struct SfSlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSlMatrix;
typedef struct SfSlRequest {
    SfSlVec *from;
    SfSlVec *to;
    uint8_t *ignore;
    int32_t ignore_target;
    SfSlVec *dir;
    SfSlVec *angles;
    int32_t length;
    uint8_t *no_hit;
    SfSlVec *hit_pos;
    SfSlVec *hit_normal;
    int32_t hit_info;
    int32_t *window_hit;
    void *window_info;
} SfSlRequest;
typedef struct SfSlWindow { SfSlVec normal; SfSlVec pos; uint8_t *owner; } SfSlWindow;
typedef struct SfSlSniper {
    uint8_t pad_00[12];
    int32_t bones_hit;
    uint8_t pad_10[8];
    int16_t gobj_hit;
    uint8_t pad_1a[74];
    int32_t window_hit[1];
    int32_t window_info[1];
    uint8_t pad_6c[16];
    int32_t windows[7];
    SfSlWindow records[7];
    int32_t window_count;
} SfSlSniper;
typedef struct SfSlAim {
    uint32_t flags;
    uint8_t pad_04[68];
    int16_t material;
    int16_t pad_4a;
    SfSlVec hit_pos;
    uint8_t pad_5c[16];
    SfSlVec hit_normal;
    uint8_t pad_7c[16];
    SfSlHit last;
    uint8_t pad_dc[16];
    SfSlVec test_pos;
    SfSlVec aim_dir;
} SfSlAim;

extern uint8_t SniperModeHasScope(uint8_t *gobj);
extern uint8_t gMultiPlayerFlag;
extern SfSlHit *losBlocker;
extern SfSlHit *losTestHit;
extern int32_t losResultCount;
extern int32_t losResultGobjs[];
extern SfSlHit *losResultHits[];
extern void LOSGetGobjLOSTestPoint(uint8_t *gobj, SfSlVec *point);
extern void sf_func_8004AAF0(uint8_t *gobj, uint8_t *camera, SfSlVec *out);
extern int32_t _LOSPointAlongAngleDirectionYXZ(SfSlRequest *req);
extern int32_t _LOSPointAlongDirection(SfSlRequest *req);
extern void AnimateGobjRequestAim(uint8_t *gobj, SfSlVec *point, uint32_t target, uint8_t use_gobj, uint8_t kind, uint8_t request, int32_t data);
extern void SniperCheckHits(uint8_t *gobj, int32_t weapon);
extern void LOSCopySortedHits(SfSlAim *aim);
extern int32_t TextIsStringShowing(int32_t id);
extern void TextRemoveString(int32_t id);

#define SL_PLAYER(g) (*(uint8_t **)((g) + 32))
#define SL_PARAM(p, flag, src, dst) \
    if (*(int32_t *)((p) + (flag)) == 0) { \
        (dst).x = ((SfSlVec *)((p) + (src)))->x; \
    } else { \
        (dst) = *(SfSlVec *)((p) + (src)); \
    }

void SniperCheckLOS(uint8_t *gobj)
{
    uint8_t *pi = SL_PLAYER(gobj);
    SfSlAim *ai = *(SfSlAim **)(gobj + 20);
    uint8_t *cam = *(uint8_t **)(pi + 248);
    int32_t weapon = *(int32_t *)(pi + 540);
    int32_t hits = *(int32_t *)(pi + 228);
    int32_t text1 = *(int32_t *)(pi + 1416);
    int32_t text3 = *(int32_t *)(pi + 1424);
    SfSlSniper *sn = (SfSlSniper *)(pi + 536);
    SfSlVec dir;
    SfSlVec pos;
    SfSlVec a;
    SfSlVec b;
    SfSlRequest req;
    uint8_t nohit;
    SfSlHit *blocker;
    int32_t t;
    int32_t n;
    int32_t i;

    if (!SniperModeHasScope(gobj)) {
        if (weapon == 7 || (weapon == 8 || weapon == 9)) {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, dir)
            LOSGetGobjLOSTestPoint(gobj, &pos);
            if (weapon == 8) {
                a = *(SfSlVec *)(*(uint8_t **)(gobj + 12) + 128);
                dir.y = a.y;
                pos.y += 160;
            }
        } else {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, a)
            SL_PARAM(*(uint8_t **)(cam + 164), 2596, 2652, b)
            dir.x = a.x - b.x;
            dir.y = a.y - b.y;
            dir.z = a.z - b.z;
            sf_func_8004AAF0(gobj, cam, &pos);
        }
        ai->aim_dir = dir;
        req.from = &pos;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.angles = &dir;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = sn->window_hit;
        req.window_info = sn->window_info;
        _LOSPointAlongAngleDirectionYXZ(&req);
    } else {
        SfSlMatrix *m;

        sf_func_8004AAF0(gobj, cam, &a);
        m = ***(SfSlMatrix ****)(SL_PLAYER(gobj) + 248);
        b.x = m->m[0][2];
        b.y = m->m[1][2];
        b.z = m->m[2][2];
        b.y = -b.y;
        ai->aim_dir = b;
        req.from = &a;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.dir = &b;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = (int32_t *)(pi + 636);
        req.window_info = pi + 640;
        _LOSPointAlongDirection(&req);
    }
    ai->flags = (ai->flags & ~0x20000) | ((nohit & 1) << 17);
    AnimateGobjRequestAim(gobj, &ai->hit_pos, 0, 0, 0, 0, 7);
    SniperCheckHits(gobj, hits);
    LOSCopySortedHits(ai);
    if (losTestHit != 0) {
        ai->test_pos = losTestHit->pos;
    } else {
        ai->test_pos = ai->hit_pos;
    }
    if (text1 != -1) {
        if (!TextIsStringShowing(text1)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1416) = -1;
        } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
            TextRemoveString(text1);
            *(int32_t *)(SL_PLAYER(gobj) + 1416) = -1;
        }
    }
    if (gMultiPlayerFlag) {
        t = *(int32_t *)(SL_PLAYER(gobj) + 1420);
        if (t != -1) {
            if (!TextIsStringShowing(t)) {
                *(int32_t *)(SL_PLAYER(gobj) + 1420) = -1;
            } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
                TextRemoveString(t);
                *(int32_t *)(SL_PLAYER(gobj) + 1420) = -1;
            }
        }
    }
    if (text3 != -1) {
        if (!TextIsStringShowing(text3)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1424) = -1;
        } else if (sn->gobj_hit == -1 || !sn->bones_hit) {
            TextRemoveString(text3);
            *(int32_t *)(SL_PLAYER(gobj) + 1424) = -1;
        }
    }
    ai->material = 25;
    if (losBlocker != 0) {
        blocker = losBlocker;
        ai->hit_pos = blocker->pos;
        ai->hit_normal = blocker->normal;
        if (SlIsObj(&ai->last) && SlId(blocker) != SlId(&ai->last)) {
            if (text1 != -1) {
                TextRemoveString(text1);
                *(int32_t *)(SL_PLAYER(gobj) + 1416) = -1;
            }
            if (gMultiPlayerFlag) {
                int32_t u = *(int32_t *)(SL_PLAYER(gobj) + 1420);
                if (u != -1) {
                    TextRemoveString(u);
                    *(int32_t *)(SL_PLAYER(gobj) + 1420) = -1;
                }
            }
            if (text3 != -1) {
                TextRemoveString(text3);
                *(int32_t *)(SL_PLAYER(gobj) + 1424) = -1;
            }
        }
        ai->last = *blocker;
        {
            int32_t mat = losBlocker->poly[1];

            ai->material = mat & 0x1F;
        }
    } else {
        nohit = 1;
    }
    n = losResultCount;
    if ((uint32_t)n > 7)
        n = 7;
    for (i = 0; i < n; i++) {
        SfSlHit *h;
        SfSlWindow *r;

        r = &sn->records[i];
        h = losResultHits[i];
        sn->windows[i] = losResultGobjs[i];
        r->normal = h->normal;
        r->pos = h->pos;
        r->owner = h->owner;
    }
    sn->window_count = n;
}
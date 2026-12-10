#include "sf2/recovered.h"

/* SF3 retail NPCPointIQ at 0x8007C7CC, 2096 bytes. Ported from SF2
 * src/recovered/sf2_sweep_round37.c, with SF3 follow-goal selection and the
 * no-grenade-alert path-repick case read from the actual retail routine.
 * Ranks linked path points and their neighbours by distance from the goal,
 * then applies follow-direction and fallback movement rules. Layout views
 * describe the fields accessed by this routine. Names follow the SF2 MAP. */

int32_t NPCPointIQ(uint8_t *obj, uint8_t *path)
{
    typedef struct {
        int32_t vx, vy, vz, pad;
    } SfNpqVec;
    typedef struct {
        int16_t x, y, z;
        uint16_t flags;
        int8_t links[3];
        uint8_t pad;
    } SfNpqPoint;
    typedef struct {
        uint32_t flags;
        uint8_t pad4[4];
        uint8_t *ai;
        uint8_t pad0c[2];
        int16_t dist;
        uint8_t pad10[2];
        uint8_t cur;
        uint8_t name;
        uint8_t pad14;
        uint8_t follow;
    } SfNpqNpc;
    extern SfNpqVec sfNpqPc __asm__("pcPos");
    extern SfNpqVec sfNpqNpc __asm__("npcPos");
    extern uint8_t npcGrenadeLandedCheck;
    extern uint8_t *D_8012D7B4;
    extern uint8_t *gNPCGrenadeGobj;
    extern int32_t sfNpqDist(SfNpqVec *a, SfNpqVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfNpqNormal(SfNpqVec *in, SfNpqVec *out) __asm__("GTEMath_VectorNormal");
    extern int32_t sfNpqInDir(SfNpqVec *pos, SfNpqVec *dir, SfNpqVec *target) __asm__("npcIsPosInThisDirection");
    extern int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous);
#define SF_NPQ_PATH ((SfNpqPoint *)path)
    SfNpqVec pt;
    SfNpqVec mid;
    int32_t da;
    int32_t db;
    int32_t dist;
    int32_t best;
    int32_t d2;
    SfNpqNpc *npc = *(SfNpqNpc **)(obj + 28);
    uint8_t *ai = npc->ai;
    SfNpqVec *goal = (SfNpqVec *)ai;
    int32_t range = 0;
    int32_t skip = -1;
    int32_t noGrenadeAlert = 0;
    int32_t next;
    int32_t cur;
    uint32_t kind;
    int32_t i;
    int32_t j;
    int32_t link;
    int32_t link2;
    uint8_t name;
    uint8_t ck;

    if (npc->flags & 0x20000000) {
        if (npc->follow != 0xFF) {
            mid.vx = SF_NPQ_PATH[npc->follow].x;
            mid.vy = SF_NPQ_PATH[npc->follow].y;
            mid.vz = SF_NPQ_PATH[npc->follow].z;
            sfNpqDist(&mid, &sfNpqPc, &da);
            sfNpqDist(&mid, &sfNpqNpc, &db);
            if (npc->dist > 0xA00) {
                goal = &sfNpqPc;
            } else if (da < db || npc->dist < 0x280) {
                goal = &mid;
            } else {
                goal = &sfNpqNpc;
            }
        } else {
            goal = &sfNpqPc;
        }
        range = 0x100;
    } else if (npc->flags & 0x10000000) {
        mid.vx = SF_NPQ_PATH[npc->follow].x;
        mid.vy = SF_NPQ_PATH[npc->follow].y;
        mid.vz = SF_NPQ_PATH[npc->follow].z;
        goal = &mid;
        range = 1;
    } else {
        ck = npcGrenadeLandedCheck;
        if (ck) {
            if (ck & 1) {
                sfNpqDist(*(SfNpqVec **)(D_8012D7B4 + 12), &sfNpqNpc, &dist);
                if (dist < 0xA00) {
                    goal = *(SfNpqVec **)(D_8012D7B4 + 12);
                    range = 0x780;
                }
            } else if (ck & 2) {
                sfNpqDist(*(SfNpqVec **)(gNPCGrenadeGobj + 12), &sfNpqNpc, &dist);
                if (dist < 0x500) {
                    goal = *(SfNpqVec **)(gNPCGrenadeGobj + 12);
                    range = 0x3C0;
                }
            }
        } else {
            noGrenadeAlert = 1;
        }
        mid.vx = (goal->vx + sfNpqPc.vx) >> 1;
        mid.vy = goal->vy;
        mid.vz = (goal->vz + sfNpqPc.vz) >> 1;
        goal = &mid;
    }
    if (range == 0) {
        name = npc->name;
        range = 32000;
        if (name >= 10) {
            range = (100 - name) << 5;
        }
    }
    next = npc->cur;
    pt.vx = SF_NPQ_PATH[next].x;
    pt.vy = SF_NPQ_PATH[next].y;
    pt.vz = SF_NPQ_PATH[next].z;
    sfNpqDist(&pt, goal, &best);
    best = abs(best - range);
    cur = next;
    if (((SF_NPQ_PATH[next].flags & 0xF00) >> 8) == 7 && !(npc->flags & 1)) {
        skip = 7;
    }
    for (i = 0; i < 3; i++) {
        link = *(SF_NPQ_PATH[cur].links + i);
        kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
        if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
            pt.vx = SF_NPQ_PATH[link].x;
            pt.vy = SF_NPQ_PATH[link].y;
            pt.vz = SF_NPQ_PATH[link].z;
            sfNpqDist(&pt, goal, &dist);
            dist = abs(dist - range);
            for (j = 0; j < 3; j++) {
                link2 = *(SF_NPQ_PATH[link].links + j);
                if (link2 >= 0 && link2 != cur && link2 != link && link2 != 1 && link2 != skip) {
                    pt.vx = SF_NPQ_PATH[link2].x;
                    pt.vy = SF_NPQ_PATH[link2].y;
                    pt.vz = SF_NPQ_PATH[link2].z;
                    sfNpqDist(&pt, goal, &d2);
                    d2 = abs(d2 - range);
                    if (d2 < dist) {
                        dist = d2;
                    }
                }
            }
            if (dist < best) {
                next = link;
                best = dist;
                npc->flags &= ~0x1000;
            }
        }
    }
    if (npc->flags & 0x20000000) {
        if (next != cur) {
            pt.vx = SF_NPQ_PATH[next].x - sfNpqNpc.vx;
            pt.vy = SF_NPQ_PATH[next].y - sfNpqNpc.vy;
            pt.vz = SF_NPQ_PATH[next].z - sfNpqNpc.vz;
            sfNpqNormal(&pt, &pt);
            if (sfNpqInDir(&sfNpqNpc, &pt, &sfNpqPc) >= 0) {
                next = cur;
            }
        }
    } else if (next == cur || next == ai[0x3C]) {
        if ((*(uint32_t *)&npc->pad0c & 0x30) == 0x10 || (npc->flags & 1)
            || ((*(int16_t **)(obj + 20))[0] >= 0 && !(**(uint32_t **)(obj + 20) & 0x20000) && ai[0x3B] >= 41)) {
            next = NPCPickRandomPoint(path, cur, -1);
            if (next != cur) {
                npc->flags |= 0x1000;
            }
        } else if (noGrenadeAlert) {
            npc->flags |= 0x1000;
        } else if ((*(uint32_t *)&npc->pad0c & 0x30) == 0x20 && range <= 0x3C0
                   && !(**(uint32_t **)(obj + 20) & 0x20000)) {
            SfNpqVec away;
            SfNpqVec to;

            away.vx = goal->vx - sfNpqNpc.vx;
            away.vy = goal->vy - sfNpqNpc.vy;
            away.vz = goal->vz - sfNpqNpc.vz;
            for (i = 0; i < 3; i++) {
                link = *(SF_NPQ_PATH[cur].links + i);
                kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
                if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
                    pt.vx = SF_NPQ_PATH[link].x;
                    pt.vy = SF_NPQ_PATH[link].y;
                    pt.vz = SF_NPQ_PATH[link].z;
                    to.vx = goal->vx - pt.vx;
                    to.vy = goal->vy - pt.vy;
                    to.vz = goal->vz - pt.vz;
                    if (to.vx * away.vx + to.vz * away.vz < 0) {
                        next = link;
                        npc->flags |= 0x1000;
                        break;
                    }
                }
            }
        }
    }
    return next;
}
#undef SF_NPQ_PATH


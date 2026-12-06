/* SF3 MAIN 0x80085CDC: ported from SF2 src/recovered/sf2_sweep_round14.c (sf_func_800836D8) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 drops SF2's gSysInfo 5/6 test and nests the 0x400000 flag clear; two documented register hints (clear mask v0, constant 1 v1) in that block.
 * Renamed SF2-address labels: D_8011F634->D_80122384, D_8011F880->D_801225D0, D_8011F89C->D_801225EC, func_8004B9FC->TargetCalcProb, func_8007B218->NPCViewConeCheck, func_8007E420->func_800809B8, func_80080AFC->func_800830B4. */
#include "sf2/recovered.h"

/* NPCLosUpdateOtherStuff: NPC per-frame awareness update: copies the player and NPC positions, and for player-controlled objects refreshes the visibility distance. For live NPCs it gets path info and distance, acquires a target, tests target and player visibility (honouring invisibility flags), posts the first-sighting message, and boosts the threat timer for valid enemy targets. For dead NPCs it contacts the living, measures distance to the player, drops pickups and clears death-fall scream and XA state; then it bumps the target threat counter and ticks the level countdown. */
void NPCLosUpdateOtherStuff(int32_t id) {
    typedef struct { int32_t v[4]; } V4;
    typedef struct { uint8_t pad[0x24]; uint32_t flags; } Ai;
    typedef struct { uint32_t f0; uint32_t f4; Ai *ai; uint32_t fC; } Info;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern uint8_t *gPlayerInfoFar[] __asm__("gPlayerInfo+0");
    extern uint8_t *gPlayer2InfoFar[] __asm__("sf_gPlayer2Info+0");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo+0");
    extern uint16_t gSysInfoFar[] __asm__("gSysInfo+0");
    extern uint8_t *gLevData2Far[] __asm__("gLevData2+0");
    extern int32_t D_8011F634Far[] __asm__("D_80122384+0");
    extern int32_t pcPos[];
    extern int32_t npcPos[];
    extern int32_t pathInfo;
    extern int32_t npcVisibilityDistance;
    extern uint8_t npcPCInvisibleFlag;
    extern uint8_t npcDeathfallScreamFlag;
    extern int8_t D_801225D0;
    extern uint8_t D_801225EC;
    extern void func_800830B4(void);
    extern void LevelGetPathInfo(int32_t id, int32_t *out, int32_t *path);
    extern void TargetAcquire(uint8_t *gobj, int32_t mode);
    extern int32_t NPCViewConeCheck(uint8_t *gobj, int32_t target);
    extern void func_800809B8(uint8_t *gobj);
    extern void NPCDeadContactTheLiving(uint8_t *gobj);
    extern void NPCDropPickupStuff(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void TargetCalcProb(int32_t id);
    extern void TargetSetThreatLevel(int32_t id);
    uint8_t *gobj;
    /* Register hints: retail keeps vis in s2 and info in s3; they emit no instructions. */
    register int32_t vis __asm__("$18");
    register Info *info __asm__("$19");
    Ai *ai;
    uint8_t *m;
    uint8_t *p;
    int32_t tgt;
    int32_t done;
    int32_t n;
    uint32_t flags;

    gobj = (uint8_t *)gGobjArrayFar[0][id];
    *(V4 *)pcPos = **(V4 **)(gPlayerInfoFar[0] + 0xC);
    done = 0;
    if (id == *(int16_t *)(gPlayerInfoFar[0] + 2) ||
        (gMultiPlayerFlagFar[0] != 0 && id == *(int16_t *)(gPlayer2InfoFar[0] + 2))) {
        npcVisibilityDistance = D_8011F634Far[0];
        func_800830B4();
    } else {
        info = *(Info **)(gobj + 0x1C);
        *(V4 *)npcPos = **(V4 **)(gobj + 0xC);
        vis = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0) {
            int32_t pathOut;
            int32_t dist;

            LevelGetPathInfo(*(int16_t *)(gobj + 2), &pathOut, &pathInfo);
            EGSGeometry_GetFuzzyDistancePoint2Point(npcPos, pcPos, &dist);
            *(int16_t *)((uint8_t *)info + 0xE) = dist;
            TargetAcquire(gobj, 0);
            tgt = **(int16_t **)(gobj + 0x14);
            if (tgt >= 0 && (**(uint32_t **)(gobj + 0x14) & 0x20000) &&
                (uint32_t)(*((uint8_t *)gGobjArrayFar[0][tgt] + 0x26) - 1) < 2) {
                vis = NPCViewConeCheck(gobj, tgt);
            }
            if ((npcPCInvisibleFlag != 0 || (info->f4 & 0x1000000)) &&
                (tgt == *(int16_t *)(gPlayerInfoFar[0] + 2) ||
                 (gMultiPlayerFlagFar[0] != 0 && tgt == *(int16_t *)(gPlayer2InfoFar[0] + 2)))) {
                vis = 0;
            }
            flags = info->f4;
            info->f0 = (info->f0 & ~0x40) | ((vis & 1) << 6);
            if (!(flags & 0x1000)) {
                if (tgt != *(int16_t *)(gPlayerInfoFar[0] + 2) &&
                    (gMultiPlayerFlagFar[0] == 0 || tgt != *(int16_t *)(gPlayer2InfoFar[0] + 2))) {
                    if ((flags & 0x10000) || !(**(uint32_t **)(gobj + 0x14) & 0x100000) ||
                        (vis = NPCViewConeCheck(gobj, *(int16_t *)(gPlayerInfoFar[0] + 2)), npcPCInvisibleFlag != 0) ||
                        (info->f4 & 0x1000000)) {
                        vis = 0;
                    }
                }
                if (vis != 0) {
                    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xE0000, 0, 0, 0);
                    info->f4 |= 0x1000;
                }
            }
            func_800809B8(gobj);
            p = *(uint8_t **)(gobj + 0x14);
            if ((*(uint32_t *)p & 0x20000) && tgt >= 0 && tgt != *(int16_t *)(gPlayerInfoFar[0] + 2) &&
                (gMultiPlayerFlagFar[0] == 0 || tgt != *(int16_t *)(gPlayer2InfoFar[0] + 2)) &&
                gameObjectsInfoFar[0][tgt * 0x4C + 0x2A] != 0x18 &&
                *((uint8_t *)gGobjArrayFar[0][tgt] + 0x26) != 2) {
                *(uint16_t *)(p + 0x3E) = 200;
                done = 1;
            }
        } else {
            int32_t a[4];
            int32_t b[4];
            int32_t dist2;

            ai = (*(Info **)(gobj + 0x1C))->ai;
            NPCDeadContactTheLiving(gobj);
            m = *(uint8_t **)(gPlayerInfoFar[0] + 0xC);
            b[0] = *(int16_t *)(m + 0x108);
            b[1] = *(int16_t *)(m + 0x10A);
            b[2] = *(int16_t *)(m + 0x10C);
            m = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
            a[0] = *(int32_t *)(m + 0x14);
            a[1] = *(int32_t *)(m + 0x18);
            a[2] = *(int32_t *)(m + 0x1C);
            a[1] = -a[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &dist2);
            *(int16_t *)((uint8_t *)info + 0xE) = dist2;
            if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x40080) == 0x40000) {
                if (dist2 < 0xA0) {
                    NPCDropPickupStuff(*(int16_t *)(gobj + 2));
                }
                if (((info->fC & 0x2000) || !(ai->flags & 0x1F0000)) &&
                    !(ai->flags & 0x400000)) {
                    NPCDropPickupStuff(*(int16_t *)(gobj + 2));
                }
                if ((int32_t)info->f4 < 0 &&
                    (!(info->f0 & 2) || (ai->flags & 0x400000))) {
                    SysStopGobjXA(*(int16_t *)(gobj + 2));
                    npcDeathfallScreamFlag = 0;
                    info->f4 &= 0x7FFFFFFF;
                }
                if (ai->flags & 0x400000) {
                    /* Register hints (SF1-derived technique): retail keeps the clear mask in v0 and the constant 1 in v1. */
                    register uint32_t m __asm__("$2") = 0xFFE0FFFF;
                    register uint32_t one __asm__("$3") = 1;
                    D_801225D0 = one;
                    ai->flags &= m;
                    if (ai->flags & 0x400000) {
                        ai->flags &= 0xFFBFFFFF;
                    }
                }
            }
        }
    }
    if (done == 0) {
        tgt = **(int16_t **)(gobj + 0x14);
        TargetCalcProb(id);
        if (tgt >= 0 && *(uint8_t **)(gobj + 0x1C) != 0) {
            n = (*(uint32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) >> 6) & 3;
            if (n > 0) {
                uint8_t *q = *(uint8_t **)(gobj + 0x14);

                if (*(uint32_t *)q & 0x20000) {
                    auto inline int32_t base(uint8_t *r) { return *(uint16_t *)(r + 0x3E) + 0x38; }
                    *(uint16_t *)(q + 0x3E) = base(q) + ((n - 1) << 5);
                }
            }
        }
    }
    TargetSetThreatLevel(id);
    if (gLevData2Far[0][0x2C] != 0 && D_801225EC != 0) {
        D_801225EC -= 1;
    }
}

/* NPCPickNPCTarget: chooses the target gobj id for NPC `id`. Keeps a forced target (ai+0x10) while it is alive;
 * a friendly-escort NPC (ai+4 bit 8) targets the last enemy aimed at a player; otherwise it keeps or replaces
 * its current target from the enemy list by fuzzy distance (switching to the player when the player is
 * targeting it and wins on health), falling back to the nearest living enemy. Name from the SF2 prototype
 * SYPHON.MAP by position (after NPCChangingTarget's neighbours npcReturnFirstEnemyNPCID/NPCChangingTarget). */
#include <stdint.h>

extern uint8_t **gGobjArray;
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;

extern void EGSGeometry_GetFuzzyDistancePoint2Point(int32_t a, int32_t b, int32_t *out);
extern int32_t npcGetActive(int32_t first, int32_t kind);
extern int32_t npcReturnNextEnemyNPCID(uint8_t *gobj);
extern int32_t npcReturnFirstEnemyNPCID(uint8_t *gobj);

#define HP(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8))
#define ID(g) (*(int16_t *)((g) + 2))

int32_t NPCPickNPCTarget(int32_t id)
{
    uint8_t *gobj = gGobjArray[id];
    uint8_t *ai = *(uint8_t **)(gobj + 0x1C);
    int32_t target = **(int16_t **)(gobj + 0x14);
    uint8_t *tgobj = 0;
    int32_t enemy;
    int32_t best;
    int32_t bestDist;
    int32_t prev;
    int32_t dist;
    int32_t d2;

    if (*(int32_t *)ai & 0x100000)
        return -1;
    if (HP(gPlayerInfo) <= 0)
        return target;

    if (target >= 0) {
        tgobj = gGobjArray[target];
        if (HP(tgobj) < 0 || (*(int32_t **)(tgobj + 0x1C) && !(**(int32_t **)(tgobj + 0x1C) & 0x80))) {
            target = -1;
            *(int32_t *)ai &= ~0x40000;
        }
    }

    if (*(int16_t *)(ai + 0x10) >= 0) {
        int32_t forced = *(int16_t *)(ai + 0x10);
        tgobj = gGobjArray[forced];
        if (HP(tgobj) < 0) {
            *(int16_t *)(ai + 0x10) = -1;
        } else if (tgobj[0x26] != 2 || (*(int32_t *)ai & 0x80)) {
            return forced;
        }
    }

    if (*(int32_t *)(ai + 4) & 8) {
        for (enemy = npcGetActive(0, 5); enemy >= 0; enemy = npcGetActive(-1, 5)) {
            uint8_t *g = gGobjArray[enemy];
            if (HP(g) >= 0 && (*(int16_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26) & 0x1F) > 0) {
                int32_t pid = **(int16_t **)(g + 0x14);
                if (pid == ID(gPlayerInfo) || (gMultiPlayerFlag && pid == ID(gPlayer2Info))) {
                    target = enemy;
                    *(int32_t *)(ai + 4) |= 0x10;
                }
            }
        }
    } else {
        enemy = npcReturnFirstEnemyNPCID(gobj);
        if (target >= 0) {
            uint8_t *state = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            prev = *(uint16_t *)(state + 0x2C);
            EGSGeometry_GetFuzzyDistancePoint2Point(*(int32_t *)(gobj + 0xC), *(int32_t *)(tgobj + 0xC), &dist);
            if (*(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) <= 0) {
                if (*(int32_t *)ai & 0x40000) {
                    target = -1;
                    *(int32_t *)ai &= ~0x40000;
                }
                if ((int16_t)prev != -1 && ((int16_t)prev & 0x8000))
                    target = prev & 0x7FFF;
            }
            if (target >= 0) {
                if (!(*(int32_t *)ai & 0x40000)) {
                    if ((enemy == ID(gPlayerInfo) || (gMultiPlayerFlag && enemy == ID(gPlayer2Info)))
                        && target != ID(gPlayerInfo)
                        && (!gMultiPlayerFlag || target != ID(gPlayer2Info))
                        && (*(int32_t *)(ai + 4) & 0x1000)
                        && **(int16_t **)(tgobj + 0x14) != id
                        && **(int16_t **)(gPlayerInfo + 0x14) == id
                        && *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) / 2 < *(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x14) + 0x3E)) {
                        if ((uint8_t)(gGobjArray[target][0x26] - 1) < 2)
                            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = target;
                        target = ID(gPlayerInfo);
                    } else {
                        bestDist = 0x7FFFFFFF;
                        best = -1;
                        if (enemy >= 0) do {
                            uint8_t *g = gGobjArray[enemy];
                            if (HP(g) > 0 && enemy != target) {
                                EGSGeometry_GetFuzzyDistancePoint2Point(*(int32_t *)(gobj + 0xC), *(int32_t *)(g + 0xC), &d2);
                                if (d2 < bestDist) {
                                    bestDist = d2;
                                    best = enemy;
                                }
                            }
                            enemy = npcReturnNextEnemyNPCID(gobj);
                        } while (enemy >= 0);
                        if (best >= 0) {
                            if ((int16_t)prev == (int16_t)(best | 0x8000)) {
                                EGSGeometry_GetFuzzyDistancePoint2Point(*(int32_t *)(gobj + 0xC), *(int32_t *)(tgobj + 0xC), &d2);
                                if (bestDist < dist - (dist >> 3))
                                    target = best;
                            } else if ((uint8_t)(gGobjArray[best][0x26] - 1) < 2) {
                                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = best;
                            }
                        } else {
                            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = -1;
                        }
                    }
                }
                if (target >= 0)
                    return target;
            }
        }

        if (!(*(int32_t *)ai & 0x40000)) {
            bestDist = 0x7FFFFFFF;
            best = -1;
            if (enemy >= 0) do {
                uint8_t *g = gGobjArray[enemy];
                if (HP(g) > 0) {
                    EGSGeometry_GetFuzzyDistancePoint2Point(*(int32_t *)(gobj + 0xC), *(int32_t *)(g + 0xC), &d2);
                    if (d2 < bestDist) {
                        bestDist = d2;
                        best = enemy;
                    }
                }
                enemy = npcReturnNextEnemyNPCID(gobj);
            } while (enemy >= 0);
            if (best >= 0) {
                target = best;
                *(int32_t *)(ai + 4) &= ~0x20;
            }
        }
    }
    return target;
}

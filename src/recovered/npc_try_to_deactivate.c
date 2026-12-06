/* SF3 MAIN 0x8008355C: ported from SF2 src/recovered/sf2_sweep_round11.c (NPCTryToDeactivate) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the path-node field as negative / non-negative (SF2: == -1 / != -1).
 * Renamed SF2-address labels: D_8011F898->D_801225E8, sf_func_800777FC->NPCIsSpecial. */
#include "sf2/recovered.h"

/* NPCTryToDeactivate: Picks the lowest-priority active NPC that is out of view (or any when forced) and deactivates it, rate-limited by tick. */
void NPCTryToDeactivate(int32_t force, int32_t id)
{
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerCameraF8_l[] __asm__("gPlayerCameraF8");
    extern uint32_t deactivatedIDTick;
    extern int16_t generatedID;
    extern uint32_t D_801225E8;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    extern uint8_t NPCIsSpecial(int32_t id);
    extern uint8_t EGSDisplayHMDInActiveSector(uint8_t *camera, uint8_t *frame);
    extern void NPCDeactivateImmediate(int32_t id);
    uint32_t tick = gExeTick_l[0];
    int32_t player = **(int16_t **)(gPlayerInfo_l[0] + 20);
    int32_t best = 0;
    uint8_t *bestG;
    int32_t n;
    uint8_t *g;

    bestG = 0;
    if (tick - deactivatedIDTick < 6)
        return;
    if (generatedID >= 0 && tick - D_801225E8 < 21)
        return;
    for (n = npcGetActive(0, 5); n >= 0; n = npcGetActive(-1, 5)) {
        uint32_t *info;
        int32_t score;

        g = ((uint8_t **)gGobjArray_l[0])[n];
        info = *(uint32_t **)(g + 28);
        if (g[39] & 1)
            continue;
        if (NPCIsSpecial(n) && !(*info & 4))
            continue;
        if (!force && !(*info & 4)
            && (*(int16_t *)(*(uint8_t **)(g + 24) + 8) >= 0 || g[38] == 17
                || (*(uint8_t **)(g + 8))[8] & 0x40)
            && EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8)))
            continue;
        if (n == player)
            continue;
        score = (int16_t)((int16_t *)info)[7];
        if (*info & 4)
            score += 100;
        if (!EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8))) {
            score += 1000000;
        } else {
            if (g[38] != 17 && !((*(uint8_t **)(g + 8))[8] & 0x40))
                score += 100000;
            if (*(int16_t *)(*(uint8_t **)(g + 24) + 8) < 0)
                score += 10000;
            if (!(*info & 0x40))
                score += 1000;
        }
        if (best < score) {
            best = score;
            bestG = g;
        }
    }
    if (bestG) {
        uint16_t rid = *(uint16_t *)(bestG + 2);

        NPCPopAddID = id;
        NPCPopRemoveID = rid;
        deactivatedIDTick = gExeTick_l[0];
        NPCDeactivateImmediate((int16_t)rid);
    } else {
        uint8_t *self = ((uint8_t **)gGobjArray_l[0])[id];

        if (!(self[39] & 1) && !NPCIsSpecial(id))
            self[39] |= 2;
    }
}

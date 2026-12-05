/* SF3 INIT +0xBEB8: ported from SF2 src/recovered/overlay_sweep_round8.c (NPCInit) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F860->D_801225B0, D_8011F870->D_801225C0, D_8011F874->D_801225C4, D_8011F880->D_801225D0, D_8011F898->D_801225E8, D_8011F89C->D_801225EC, D_8011F8C8->D_80122618, D_8011F8D8->D_80122628, D_801340E8->D_80137C6C, D_801348DC->D_80138460. */
#include "sf2/recovered.h"

/* NPCInit: January SYPHON.MAP name. Resets the NPC activation, generator, pop and visibility globals and initialises
 * the five movement info records. */
void NPCInit(void) {
    extern int16_t D_801225B0;
    extern int16_t D_801225C0;
    extern int16_t D_801225C4;
    extern int8_t D_801225D0;
    extern int32_t D_801225E8;
    extern uint8_t D_801225EC;
    extern int16_t D_80122618[3];
    extern int16_t D_80122628;
    extern int32_t D_80138460[11];
    extern uint8_t D_80137C6C[5][0x190];
    extern int8_t NPCEndActivationFlag;
    extern int8_t NPCNumActive;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int16_t aimID;
    extern int16_t bossSafeThreshold;
    extern int16_t generatedID;
    extern int16_t generatorSlotID;
    extern int32_t npcCluelessVisibilityOverride;
    extern int32_t npcCombatVisibilityOverride;
    extern int8_t npcDeathfallScreamFlag;
    extern void LOSOverride(int32_t a, int32_t b);
    extern void MovementInfoInit(void *m);
    int32_t i;
    { int32_t v = -1; for (i = 10; i >= 0; i--) { D_80138460[i] = v; } }
    { int16_t v = -1; for (i = 2; i >= 0; i--) { D_80122618[i] = v; } }

    NPCNumActive = 0;
    NPCEndActivationFlag = 0;
    aimID = -1;
    generatedID = -1;
    D_801225E8 = -0x28;
    generatorSlotID = -1;
    D_801225C0 = -1;
    D_801225C4 = -1;
    npcDeathfallScreamFlag = 0;
    D_801225D0 = 0;
    LOSOverride(0, -1);
    D_801225EC = 0x8C;
    NPCPopRemoveID = -1;
    NPCPopAddID = -1;
    D_801225B0 = -1;
    bossSafeThreshold = 0x800;
    D_80122628 = -1;
    for (i = 0; i < 5; i++) {
        MovementInfoInit(D_80137C6C[i]);
    }
    npcCluelessVisibilityOverride = -1;
    npcCombatVisibilityOverride = -1;
}

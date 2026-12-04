#include "sf3/script.h"

/* ssVarSetInfo: SYPHON.MAP name by position (SF2 order: after ssNpcTrackElevator, before ssLevelDisableNPCs; SF2
 * stores a gPlayerInfo halfword into a script variable). The SF3 version picks the stored value by kind: 0 the
 * player-record halfword (gPlayerInfo +0xE4), 1/2 the absolute Z/X position of the object at 0x801236FC divided by
 * 32, 3..6 the halfwords ssNearestChainDistance, gInterfaceHighlightSlot, gLevelStageIndex, gLevelStage; any other
 * kind stores 0. The variable selector's bit 15 picks the level script. */
extern uint8_t *gLevelSerial;
extern int32_t gPlayerInfoE4;
extern uint16_t ssNearestChainDistance;
extern uint16_t gInterfaceHighlightSlot;
extern uint16_t gLevelStageIndex;
extern uint16_t gLevelStage;

/* Keep the position-case tests in their original branch blocks. */
static inline int32_t ssVarInfoKind(int32_t kind)
{
#ifdef SF_PS1_MATCHING
    __asm__ volatile("" : : : "$2");
#endif
    return kind;
}

static inline void iSsVarSetInfo(uint16_t var, int32_t kind)
{
    uint8_t *data = *(uint8_t **)(gLevelSerial + 12);
    SfScriptView *script;
    uint16_t *slot;
    int32_t v;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    slot = (uint16_t *)((uint8_t)var * 2 + (uint32_t)script->vars_0c);
    if (kind == 0) {
        *slot = gPlayerInfoE4;
    } else if (kind == 1) {
        v = *(int32_t *)(data + 28);
        if (v < 0) {
            v = -v;
        }
        *slot = v >> 5;
    } else if (ssVarInfoKind(kind) == 2) {
        v = *(int32_t *)(data + 20);
        if (v < 0) {
            v = -v;
        }
        *slot = v >> 5;
    } else if (ssVarInfoKind(kind) == 3) {
        goto kind3;
    } else if (kind == 4) {
        goto kind4;
    } else if (kind == 5) {
        goto kind5;
    } else if (kind == 6) {
        *slot = gLevelStage;
    } else {
        *slot = 0;
    }
    return;
kind5:
    *slot = gLevelStageIndex;
    return;
kind4:
    *slot = gInterfaceHighlightSlot;
    return;
kind3:
    *slot = ssNearestChainDistance;
}

void ssVarSetInfo(uint32_t var, int32_t kind)
{
    iSsVarSetInfo(var, kind);
}

#include "sf3/recovered.h"

/* LevelObjectiveAdd: SF2 SYPHON.MAP name by position (276 bytes in both games). Marks objective 'bit' as added
 * (three objective masks at +12/+16/+20) the first time it is set, and - at most once per exe tick - announces it:
 * drops a pending contact message, plays the given quip (-1: none) and, without a quip, queues the delayed
 * objective message (the XA variant while the player radio is busy). sf_* globals are guess names. */
void LevelObjectiveAdd(int32_t bit, int32_t quip)
{
    extern uint8_t *gObjectives;
    extern int32_t sf_level_objective_tick_801222BC;
    extern uint8_t sf_level_objective_msg_pending_80122314;
    extern int32_t gExeTick;
    extern uint8_t gPlayerRadioFlag;
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(int32_t a);
    extern int32_t ObjectDoQuip(int32_t quip);
    extern void iLevelAddingObjectiveMsgDelayed(uint32_t unused);
    extern void iLevelAddingObjectiveMsgDelayedByXA(void);
    uint8_t *obj = gObjectives;
    uint32_t mask;
    int32_t r;
    int16_t q;

    if (obj == 0)
        return;
    mask = 1 << bit;
    if (((uint32_t *)obj)[3] & mask)
        return;
    ((uint32_t *)obj)[3] |= mask;
    ((uint32_t *)obj)[4] |= mask;
    ((uint32_t *)obj)[5] |= mask;
    if (sf_level_objective_tick_801222BC == gExeTick)
        return;
    if (sf_level_objective_msg_pending_80122314)
        LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(0);
    sf_level_objective_msg_pending_80122314 = 0;
    q = quip;
    if (q != -1)
        r = ObjectDoQuip(q);
    else
        r = -1;
    if (r != -1) {
        sf_level_objective_msg_pending_80122314 = 1;
    } else if (gPlayerRadioFlag) {
        sf_level_objective_msg_pending_80122314 = 1;
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayed, 1, 0);
    }
    sf_level_objective_tick_801222BC = gExeTick;
}
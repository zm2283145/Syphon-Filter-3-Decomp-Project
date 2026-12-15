/* SF3 unit: script_flag2_is_set | ssScriptFlag2IsSet */
#include "sf3/recovered.h"

/* SF3-only script condition between ssHARD and ssScriptFlagIsSet: returns the byte at 0x80122278.
 * Function and global names are guesses; the unsized declaration keeps absolute (lui) addressing. */
extern uint8_t ssScriptFlag2[];

uint32_t ssScriptFlag2IsSet(void)
{
    return ssScriptFlag2[0];
}
/* SF3 unit: script_flag_is_set | ssScriptFlagIsSet */
#include "sf3/recovered.h"

/* SF3-only script condition between ssHARD and ssNpcIsDown: returns the script byte flag at
 * 0x80122049 (sdata, next to ssLinkedGobjActive). Names are best guesses (no SF2/SF1 counterpart;
 * the 12-byte SF2 prototype SysSoundGetStereoFlag masks the same but SF3's real
 * SysSoundGetStereoFlag is at 0x8008F4A0 beside SysSoundSetStereoFlag). */
extern uint8_t ssScriptFlag;

uint32_t ssScriptFlagIsSet(void)
{
    return ssScriptFlag;
}
/* SF3 unit: script_level_flag_is_set | ssLevelFlagIsSet */
#include "sf3/script.h"

/* SF3-only script condition; function and global names are guesses. */
extern uint32_t ssLevelFlags;

uint32_t ssLevelFlagIsSet(uint32_t flag)
{
    return (ssLevelFlags & (1 << flag)) != 0;
}

/* SF3 unit: script_npc_is_active_flagged | ssNpcIsActiveAndFlagged */
#include "sf3/script.h"

/* SF3-only script condition; name is a guess. */
uint8_t ssNpcIsActive(uint16_t index);

uint32_t ssNpcIsActiveAndFlagged(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);
    uint32_t result = 0;

    if (ssNpcIsActive(index)) {
        if (*(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 8u) + 8u) & 0x40) result = 1;
    }
    return result;
}




/* SF3 unit: script_gabe_return_saved_point | ssGabeReturnToSavedPoint */
#include "sf3/recovered.h"

/* SF3-only script command after ssGabeTeleport: runs a player routine (0x800491FC, which re-places the
 * player via TerrainZoom/ratan2 from a saved point) on player 0. All names here are guesses. */
extern SfAddress gPlayerInfo[];
void sf3_player_return_to_saved_point(SfAddress player);

void ssGabeReturnToSavedPoint(void)
{
    sf3_player_return_to_saved_point(gPlayerInfo[0]);
}
/* SF3 unit: script_npc_make_cop_alt | ssNpcMakeCopAlerted */
#include "sf3/script.h"

/* SF3-only variant of ssNpcMakeCop that sets the +0xc bit 14; name is a guess. */
void ssNpcMakeCopAlerted(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->cop = 1;
    *(uint32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0xcu) |= 0x4000u;
    **(int16_t **)(uintptr_t)(gobj + 0x14u) = -1;
}

/* SF3 unit: script_controller_vibrate | ssControllerVibrate */
#include "sf3/recovered.h"

/* SF3-only script command (between ssNpcRadarBlink and ssNpcSetAggression): controller vibration.
 * Function name is a guess; EGSDeviceControllerVibrate is the existing SF3 name of the callee. */
void ssControllerVibrate(void)
{
    EGSDeviceControllerVibrate(1, 0, 80, 1);
}
/* SF3 unit: script_npc_brightness | ssNpcSetBrightness */
#include "sf3/script.h"

/* SF3-only script command (model byte +9 = value + 128); name is a guess. */
void ssNpcSetBrightness(int16_t index, uint8_t value)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ_FIELD(index, 8u) + 9u) = value + 128;
}


/* SF3 unit: script_gobj_set_data2 | ssGobjSetCollisionValue */
#include "sf3/script.h"

/* SF3-only script action; name is a guess. */
void ssGobjSetCollisionValue(uint32_t index, int32_t value)
{
    SfAddress gobj = SS_GOBJ(index);

    *(int16_t *)(gameObjectsInfo + (uint16_t)index * 76 + 0x28) = value;
    *(int32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x140u) = value;
}

/* SF3 unit: script_objective_op | ssObjectiveOp */
#include "sf3/recovered.h"

/* SF3 merges the SF2 ssObjective* / ssParameter* script commands into
 * operation switches. Operation 2 calls LevelMissionFailed at 0x8002E528
 * with the secondary flag set only for the objective variant. gObjectives and LevelObjectiveAdd are SF2
 * prototype SYPHON.MAP counterpart names. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10;
    uint32_t word_14;
    uint32_t word_18;
    uint32_t parameter_failed_1c;
    uint32_t parameters_20;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;

void LevelObjectiveAdd(int16_t objective, int32_t message);
void LevelMissionFailed(int16_t objective, int32_t message, uint8_t secondary);
void LevelObjectiveFail(int16_t objective);
void ssObjectiveOp(uint16_t operation, int32_t objective)
{
    if (operation == 0) {
        LevelObjectiveAdd(objective, -1);
    } else if (operation == 1) {
        if (gObjectives != NULL) {
            uint32_t mask = ~(1u << objective);

            gObjectives->enabled_0c &= mask;
            gObjectives->word_10 &= mask;
            gObjectives->word_14 &= mask;
        }
    } else if (operation == 2) {
        LevelMissionFailed(objective, -1, 1);
    } else if (operation == 3) {
        if (gObjectives != NULL) {
            gObjectives->failed_08 |= 1u << objective;
        }
    } else if (operation == 4) {
        LevelObjectiveFail(objective);
    }
}

/* SF3 unit: script_parameter_op | ssParameterOp */
#include "sf3/recovered.h"

/* SF3 merges the SF2 ssObjective* / ssParameter* script commands into
 * operation switches. Operation 2 calls LevelMissionFailed at 0x8002E528
 * with the secondary flag set only for the objective variant. gObjectives and LevelObjectiveAdd are SF2
 * prototype SYPHON.MAP counterpart names. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10;
    uint32_t word_14;
    uint32_t word_18;
    uint32_t parameter_failed_1c;
    uint32_t parameters_20;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;

void LevelObjectiveAdd(int16_t objective, int32_t message);
void LevelMissionFailed(int16_t objective, int32_t message, uint8_t secondary);
void LevelObjectiveFail(int16_t objective);
void ssParameterOp(uint16_t operation, int32_t parameter)
{
    if (operation == 0) {
        if (gObjectives != NULL) {
            gObjectives->parameters_20 |= 1u << parameter;
        }
    } else if (operation == 1) {
        if (gObjectives != NULL) {
            gObjectives->parameters_20 &= ~(1u << parameter);
        }
    } else if (operation == 2) {
        LevelMissionFailed(parameter, -1, 0);
    }
}

/* SF3 unit: script_linked_gobj_op | ssLinkedGobjOp */
#include "sf3/script.h"

/* SF3-only script command; function and global names are guesses. */
extern int16_t ssLinkedGobjA;
extern int16_t ssLinkedGobjB;
extern uint8_t ssLinkedGobjActive;

void ssLinkedGobjOp(uint16_t operation)
{
    if (operation == 0) {
        ssLinkedGobjActive = 1;
        SysPostMessage(16, 5, ssLinkedGobjA, ssLinkedGobjA, 0, 0, 0, 0);
        SysPostMessage(16, 5, ssLinkedGobjB, ssLinkedGobjB, 0, 0, 0, 0);
        SysPostMessage(9, 5, ssLinkedGobjA, ssLinkedGobjA, 0, 0, 0, 0);
    } else if (operation == 1) {
        ssLinkedGobjActive = 0;
    } else if (operation == 2) {
        SysPostMessage(6, 5, ssLinkedGobjA, ssLinkedGobjA, 0, 0, 0, 0);
    }
}

/* SF3 unit: script_cmd_4b | ssCmd4B */
#include "sf3/recovered.h"

/* Script command 0x4B (ssCmdArray slot; the SF2 prototype MAP has no counterpart, name kept as the ssCmdArray placeholder ssCmd4B). Plays song 0 and 24 when the argument is 0, else the given song on channel 0. Compiled with gcc-2.7.2-psx. */

/* Script command 0x4B (name unknown in the SF2 MAP; guess: start a song, 0 = default pair). */
void ssCmd4B(uint16_t song)
{
    extern void SysPlaySong(int32_t channel, int32_t song, int32_t position, int32_t flags);
    if (song == 0) {
        SysPlaySong(0, 0, 0, 0);
        SysPlaySong(1, 24, 0, 0);
    } else {
        SysPlaySong(0, song, 0, 0);
    }
}
/* SF3 unit: script_cmd_4c | ssCmd4C */
#include "sf3/recovered.h"

/* Script command 0x4C (ssCmdArray slot; no SF2 prototype counterpart, name kept as the placeholder ssCmd4C). Plays a song positioned at a gobj (gGobjArray). Compiled with gcc-2.7.2-psx. */

/* Script command 0x4C (name unknown in the SF2 MAP; guess: play a song positioned at a gobj). */
void ssCmd4C(uint16_t song, int16_t gobj)
{
    extern void SysPlaySong(int32_t channel, int32_t song, SfAddress position, int32_t flags);
    SfAddress position = gGobjArray[gobj];
    SysPlaySong(0, song, position, 0);
}

/* SF3 unit: script_cmd_4d | ssCmd4D */
#include "sf3/recovered.h"

/* Script command 0x4D (ssCmdArray slot; no SF2 prototype counterpart, name kept as the placeholder ssCmd4D). Stops a song on channel 0. Compiled with gcc-2.7.2-psx. */

/* Script command 0x4D (name unknown in the SF2 MAP; guess: stop a song). */
void ssCmd4D(uint16_t song)
{
    extern void SysStopSong(int32_t channel, int32_t song);
    SysStopSong(0, song);
}
/* SF3 unit: script_set_selected_item | ssSetSelectedItem */
#include "sf3/script.h"

/* SF3-only script command; function and global names are guesses. */
extern int16_t ssScriptSelectedItem;

void ssSetSelectedItem(int16_t item)
{
    ssScriptSelectedItem = item;
}

/* SF3 unit: script_cmd_41 | ssCmd41 */
#include "sf3/recovered.h"

/* Script command 0x41 (ssCmdArray slot ssCmd41; no SF2 prototype counterpart, placeholder name kept). Compiled with gcc-2.7.2-psx. */

/* Script command 0x41 (ssCmdArray slot; no SF2 prototype counterpart, name kept as the placeholder ssCmd41).
   Re-parents gobj a's frame hierarchy node under gobj b's frame and refreshes the hierarchy. */
void ssCmd41(int32_t a, int32_t b)
{
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    uint8_t *fa = *(uint8_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[(int16_t)a] + 8) + 0x0c);
    uint8_t *fb = *(uint8_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[(int16_t)b] + 8) + 0x0c);
    uint8_t *node = *(uint8_t **)(fa + 0x20);
    uint8_t *old = *(uint8_t **)(node + 0x20);
    *(uint8_t **)(node + 0x20) = fb;
    *(*(uint8_t **)(fa + 0x20) + 0x2c) = 1;
    *(int32_t *)(*(uint8_t **)(fb + 0x20) + 0x28) = *(int32_t *)(*(uint8_t **)(old + 0x20) + 0x28);
    *(int32_t *)(*(uint8_t **)(fb + 0x20) + 0x24) = *(int32_t *)(*(uint8_t **)(old + 0x20) + 0x24);
    EGSFrameUpdateHierarchy(fa);
}
/* SF3 unit: ss_nearest_chain_update | ssNearestChainObjectUpdate */
#include <stdint.h>

typedef struct {
    uint8_t pad00[48];
    int32_t next;
    uint8_t pad34[24];
} ChainObjectInfo;

extern ChainObjectInfo *gameObjectsInfo;
extern uint8_t *gPlayerInfo[];
extern int16_t ssScriptSelectedItem;
extern int16_t ssNearestChainId;
extern int16_t ssNearestChainPrevId;
extern uint8_t ssNearestChainValid;
extern int16_t ssNearestChainDistance;
extern int32_t ObjectIDGetFuzzyXZDistance(int32_t first, int32_t second);
extern void ObjectRadarRemove(int32_t id);

void ssNearestChainObjectUpdate(uint16_t id)
{
    uint16_t current = id;
    int16_t nearest = -1;
    int16_t bestDistance = 666;
    uint16_t first = id;
    uint16_t playerId;
    int32_t distance;
    uint32_t index, scaled;

    ssNearestChainPrevId = ssNearestChainId;
    ssNearestChainId = -1;
    playerId = *(uint16_t *)(gPlayerInfo[0] + 2);
    while ((int16_t)current != -1) {
        distance = ObjectIDGetFuzzyXZDistance((int16_t)current, (int16_t)playerId) >> 5;
        index = current;
        scaled = index << 2;
        if (distance < bestDistance) {
            bestDistance = distance;
            nearest = current;
        }
        /* Start the native 76-byte stride before the distance comparison. */
        current = ((ChainObjectInfo *)((uint8_t *)gameObjectsInfo +
                   (((scaled + index) << 2) - index) * 4))->next;
    }
    if (ssScriptSelectedItem == 0) {
        current = first;
        while ((int16_t)current != -1) {
            ObjectRadarRemove(current);
            current = gameObjectsInfo[current].next;
        }
    }
    if (nearest != -1) {
        ssNearestChainValid = 1;
        ssNearestChainId = nearest;
        ssNearestChainDistance = bestDistance;
    }
}

/* SF3 unit: ss_nearest_chain | BuildOpcodeDictionaries ssNearestChainObjectWithin */
#include "sf3/recovered.h"

/* Names are GUESSES (see file comment). */

/* Guessed names (SF3-only script helpers after ObjectIDGetFuzzyXZDistance; no SF2 counterpart):
   ssNearestChainObjectUpdate 0x800B5924 finds the object of an object-info chain (next link at +0x30) nearest to
   player 1 and records it in ssNearestChainValid/Id/Distance (gp 0x8012205E/0x80122060/0x80122064; the previous id
   goes to ssNearestChainPrevId 0x80122062). ssNearestChainObjectWithin returns whether a recorded nearest object
   exists and the given distance reaches it. Compiled with gcc-2.7.2-psx. */

extern uint8_t ssNearestChainValid;
extern int16_t ssNearestChainDistance;
extern void ssNearestChainObjectUpdate(uint16_t id);

int32_t ssNearestChainObjectWithin(uint16_t id, uint32_t distance)
{
    int32_t result;

    ssNearestChainObjectUpdate(id);
    result = 0;
    if (ssNearestChainValid)
        result = !(distance < ssNearestChainDistance);
    return result;
}

/* Called from INIT ScriptInit, not another nearest-chain helper. */
void BuildOpcodeDictionaries(void)
{
}


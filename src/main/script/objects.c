/* SF3 unit: script_generator_set_max_active | ssGeneratorSetMaxActive */
#include "sf3/script.h"

void ssGeneratorSetMaxActive(uint16_t index, uint32_t value)
{
    NPCSetGeneratorMaxActive(index, value);
}

/* SF3 unit: script_generator_begone | ssGeneratorBegone */
#include "sf3/script.h"


void NPCGeneratorDeactivateNPCsImmediate(uint32_t generator);

void ssGeneratorBegone(uint16_t generator)
{
    NPCDisableGenerator(generator);
    NPCGeneratorDeactivateNPCsImmediate(generator);
}


/* SF3 unit: script_generator_deactivate | ssGeneratorDeactivate */
#include "sf3/script.h"

void NPCGeneratorDeactivateNPCsImmediate(uint32_t index, uint32_t value);

void ssGeneratorDeactivate(uint16_t index, uint32_t value)
{
    NPCGeneratorDeactivateNPCsImmediate(index, value);
}

/* SF3 unit: script_gobj_enable | ssGobjEnable */
#include "sf3/script.h"

void ssGobjEnable(uint32_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) &= ~2;
    SysPostMessage(16, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}

/* SF3 unit: script_gobj_disable | ssGobjDisable */
#include "sf3/script.h"

void ssGobjDisable(uint32_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) |= 2;
    SysPostMessage(17, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}

/* SF3 unit: script_gobj_damage | ssGobjDamage */
#include "sf3/script.h"

void DamageGOBJ(int16_t source, int16_t weapon, int16_t target, int16_t damage, int16_t type);

void ssGobjDamage(int16_t index, int32_t damage)
{
    DamageGOBJ(-1, -1, index, damage == 666 ? -2 : (int16_t)damage, 16);
}

/* SF3 unit: script_gobj_radar_blink | ssGobjRadarBlink */
#include "sf3/main_names.h"
#include "sf3/script.h"

/* The clear call retained the SF2 setter's relocation name. */
#ifdef SF_PS1_MATCHING
void ObjectClearBlinkingRadar(uint16_t index) __asm__("ObjectSetBlinkingRadar");
#else
void ObjectClearBlinkingRadar(uint16_t index);
#endif
void ObjectSetBlinkingRadar(uint16_t index);

void ssGobjRadarBlink(uint16_t index, uint32_t on)
{
    if (on) {
        ObjectSetBlinkingRadar(index);
    } else {
        ObjectClearBlinkingRadar(index);
    }
}

/* SF3 unit: script_gobj_activation_distance | ssGobjSetActivationDist */
#include "sf3/recovered.h"

void ssGobjSetActivationDist(int16_t index, uint32_t distance)
{
    *(uint8_t *)(uintptr_t)(gGobjArray[index] + 0x25u) = (uint8_t)distance;
}

/* SF3 unit: script_gobj_show | ssGobjShow */
#include "sf3/script.h"

void ssGobjShow(int16_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) &= ~2;
}

/* SF3 unit: script_gobj_hide | ssGobjHide */
#include "sf3/script.h"

void ssGobjHide(int16_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) |= 2;
}

/* SF3 unit: script_gobj_set_state | ssGobjSetState */
#include "sf3/script.h"

void ssGobjSetState(int16_t index, uint32_t state)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) |= 1 << state;
}

/* SF3 unit: script_gobj_clear_state | ssGobjClearState */
#include "sf3/script.h"

void ssGobjClearState(int16_t index, uint32_t state)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) &= ~(1 << state);
}

/* SF3 unit: script_gobj_disable_never | ssGobjSetDisableNever */
#include "sf3/script.h"

void ssGobjSetDisableNever(int16_t index, uint32_t never)
{
    uint8_t *flags = (uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u);

    if (never) {
        *flags |= 1;
    } else {
        *flags &= ~1;
    }
}

/* SF3 unit: script_gobj_distance | ssGobjDistanceFcn */
#include "sf3/script.h"

/* ssData is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern int32_t ssData;

int32_t ssDistGobjToGobj(int16_t first, int16_t second);

void ssGobjDistanceFcn(int16_t first, int16_t second)
{
    ssData = ssDistGobjToGobj(first, second) >> 5;
}

/* SF3 unit: script_gobj_look_at | ssGobjLookAt */
#include "sf3/script.h"
void MovementGobjTeleport(void);
void movementExecuteResetFunction_ByXZLookAtGobj(void (*reset)(void), SfAddress gobj, uint32_t mode, SfAddress target, uint32_t extra);
void ssGobjLookAt(int16_t index, int16_t target) 
{
    SfAddress g = SS_GOBJ(index);
    SfAddress t = SS_GOBJ(target);

    movementExecuteResetFunction_ByXZLookAtGobj(MovementGobjTeleport, g, 0, t, 0);
}


/* SF3 unit: script_gobj_change_data | ssGobjChangeData */
#include "sf3/script.h"

void ssGobjChangeData(uint16_t index, int16_t data)
{
    *(int16_t *)(gameObjectsInfo + index * 76 + 0x4a) = data;
}

/* SF3 unit: script_gobj_message | ssGobjMessage */
#include "sf3/script.h"

/* SF3 version of the SF2 prototype ssGobjMessage. */
void ssGobjMessage(int16_t index, uint32_t message)
{
    int32_t from = *(int16_t *)(uintptr_t)(gPlayerInfo + 2u);
    SfAddress gobj = SS_GOBJ(index);
    uint8_t type = *(uint8_t *)(uintptr_t)(gobj + 0x26u);

    if (type == 8 || type == 18) {
        from = (uint16_t)index;
    }
    SysPostMessage((uint8_t)message, 2, from, (uint16_t)index, 0, 0, 0, 0);
}


/* SF3 unit: ss_human_set_direction | ssHumanSetDirection */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1E64); names from the SF2 SYPHON.MAP. */

void ssHumanSetDirection(uint32_t npc, uint32_t direction)
{
    extern void ObjectOrientHuman(SfAddress gobj, uint32_t direction);
    ObjectOrientHuman(gGobjArray[(int16_t)npc], direction);
}

/* SF3 unit: script_checkpoint | ssCheckpoint */
#include "sf3/script.h"

/* gMissionFailed is the SF2 prototype SYPHON.MAP counterpart name (absolute
 * byte here). The checkpoint message routine name is a guess. */
extern uint8_t gMissionFailedFar[];

void LevelCheckpointMsg(void);
uint32_t SaveCreateContinue(void);

void ssCheckpoint(void)
{
    if (gMissionFailedFar[0] == 0) {
        SfAddress player = gPlayerInfo;

        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(player + 0x18u) + 8u) > 0) {
            if (*(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(player + 0x10u) + 0xcu) != 6) {
                LevelCheckpointMsg();
                SaveCreateContinue();
            }
        }
    }
}

/* SF3 unit: script_script_enable | ssScriptEnable */
#include "sf3/script.h"

/* ssScriptArray is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptArray[];

void ScriptEnable(SfAddress script);

void ssScriptEnable(uint16_t script)
{
    ScriptEnable(ssScriptArray[script]);
}

/* SF3 unit: script_script_disable | ssScriptDisable */
#include "sf3/script.h"

/* ssScriptArray is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptArray[];

void ScriptDisable(SfAddress script);

void ssScriptDisable(uint16_t script)
{
    ScriptDisable(ssScriptArray[script]);
}

/* SF3 unit: script_box_enable | ssBoxEnable */
#include "sf3/recovered.h"

/* gbfHotboxOn is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint32_t *gbfHotboxOn;

void ssBoxEnable(uint16_t box)
{
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] |= mask;
}

/* SF3 unit: script_box_disable | ssBoxDisable */
#include "sf3/recovered.h"

/* gbfHotboxOn is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint32_t *gbfHotboxOn;

void ssBoxDisable(uint16_t box)
{
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] &= ~mask;
}

/* SF3 unit: script_var_inc | ssVarInc */
#include "sf3/script.h"

void ssVarInc(uint32_t var)
{
    ssVarAddValue(var, 1);
}

/* SF3 unit: script_var_dec | ssVarDec */
#include "sf3/script.h"

void ssVarDec(uint32_t var)
{
    ssVarSubValue(var, 1);
}

/* SF3 unit: script_var_add | ssVarAdd */
#include "sf3/script.h"

void ssVarAdd(uint32_t var, uint32_t value)
{
    ssVarAddValue(var, value);
}

/* SF3 unit: script_var_sub | ssVarSub */
#include "sf3/script.h"

void ssVarSub(uint32_t var, uint32_t value)
{
    ssVarSubValue(var, value);
}

/* SF3 unit: script_var_set | ssVarSet */
#include "sf3/script.h"

void ssVarSet(uint32_t var, uint32_t value)
{
    ssVarSetValue(var, value);
}

/* SF3 unit: script_var_set_point | ssVarSetPoint */
#include "sf3/script.h"

/* ssData is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern int32_t ssData;

/* Helper name is a guess; retail code is consistent with an inline. */
static inline void iSsVarSetFromData(uint16_t var)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    script->vars_0c[(uint8_t)var] = ssData;
}

void ssVarSetPoint(uint32_t var)
{
    iSsVarSetFromData(var);
}

/* SF3 unit: script_var_set_random | ssVarSetRandom */
#include "sf3/script.h"

int32_t rand(void);

/* Helper name is a guess; retail code is consistent with an inline. */
static inline void iSsVarSetRandom(uint16_t var, uint32_t range)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    script->vars_0c[(uint8_t)var] = (uint32_t)rand() % range;
}

void ssVarSetRandom(uint32_t var, uint32_t range)
{
    iSsVarSetRandom(var, range);
}


/* SF3 unit: script_npc_get_hitpoints_fcn | ssNpcGetHitpointsFcn */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B2398); names from the SF2 SYPHON.MAP. */

extern uint32_t ssData;

void ssNpcGetHitpointsFcn(int16_t index)
{
    /* gGobjArray_far: authored alias of gGobjArray; the incomplete array type keeps absolute LUI addressing. */
    extern SfAddress *gGobjArray_far[];
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray_far[0][index];
    ssData = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
}

/* SF3 unit: script_xa_play_gobj | ssXAPlayGobj */
#include "sf3/script.h"

/* ssThisXA, ssThisXATime and ssExecuteTime are SF2 prototype SYPHON.MAP
 * counterpart names; ssXAVolume (reset to 80 after each request) is a guess. */
extern uint32_t ssThisXA;
extern uint32_t ssThisXATime;
extern uint32_t ssExecuteTime;
extern int16_t ssXAVolume;

extern SfAddress *gGobjArrayFar[];

void SysPlayXA();
void ssXAPlayGobj(xa, gobj) uint16_t xa; int16_t gobj;
{
    SfScriptView *script;
    SfAddress object;
    uint32_t cue;
    uint32_t id;

    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    ssThisXA = id = xa;
    ssThisXATime = ssExecuteTime;
    object = gGobjArrayFar[0][gobj];
    if (xa & 0x1000) {
        cue = script->vars_0c[(uint8_t)xa];
    } else {
        cue = 0;
    }
    SysPlayXA(id, object, 1, cue, ssXAVolume);
    ssXAVolume = 80;
}


/* SF3 unit: script_xa_play | ssXAPlay */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_xa_commands.c); SF3 keeps ssThisXA as a word.
 * ssThisXA, ssThisXATime, ssExecuteTime: SF2 prototype SYPHON.MAP names; ssXAVolume is a guess (SF2 repo: ssXAAttenuation). */

void ssXAPlay(uint16_t xa)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    extern int32_t ssExecuteTime;
    extern uint32_t ssThisXA;
    extern int32_t ssThisXATime;
    extern int16_t ssXAVolume;
    extern void SysPlayXA(uint32_t xa, SfAddress gobj, uint32_t priority, uint32_t value, int32_t attenuation);
    uint8_t *script;
    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    ssThisXA = xa;
    ssThisXATime = ssExecuteTime;
    SysPlayXA(xa, 0, 1, (xa & 0x1000) ? (*(uint16_t **)(script + 12))[(uint8_t)xa] : 0, ssXAVolume);
    ssXAVolume = 0x50;
}

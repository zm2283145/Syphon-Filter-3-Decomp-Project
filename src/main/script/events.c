/* SF3 unit: script_xa_radio | ssXARadio */
#include "sf3/script.h"

/* ssThisXA, ssThisXATime and ssExecuteTime are SF2 prototype SYPHON.MAP
 * counterpart names; the other cells have guessed names. */
extern uint32_t ssThisXA;
extern uint32_t ssThisXATime;
extern uint32_t ssExecuteTime;
extern int16_t ssRadioXA;
extern int16_t ssRadioXAData;
extern SfScriptView *ssRadioScript;
extern int16_t gRadioModeFar[];

void ssXARadio(uint32_t xa, uint32_t data)
{
    if (gRadioModeFar[0] == 5) {
        ssThisXA = (uint16_t)xa;
    }
    ssRadioXA = xa;
    ssRadioXAData = data;
    ssThisXATime = ssExecuteTime;
    ssRadioScript = ssCurrentScript;
}

/* SF3 unit: script_xa_play_gobj_low | ssXAPlayGobjLow */
#include "sf3/script.h"

/* ssThisXA, ssThisXATime and ssExecuteTime are SF2 prototype SYPHON.MAP
 * counterpart names; ssXAVolume (reset to 80 after each request) is a guess. */
extern uint32_t ssThisXA;
extern uint32_t ssThisXATime;
extern uint32_t ssExecuteTime;
extern int16_t ssXAVolume;

extern SfAddress *gGobjArrayFar[];

void SysPlayXA();
void ssXAPlayGobjLow(xa, gobj) uint16_t xa; int16_t gobj;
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
    SysPlayXA(id, object, 0, cue, ssXAVolume);
    ssXAVolume = 80;
}



/* SF3 unit: script_xa_play_low | ssXAPlayLow */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_xa_commands.c); SF3 keeps ssThisXA as a word.
 * ssThisXA, ssThisXATime, ssExecuteTime: SF2 prototype SYPHON.MAP names; ssXAVolume is a guess (SF2 repo: ssXAAttenuation). */

void ssXAPlayLow(uint16_t xa)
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
    SysPlayXA(xa, 0, 0, (xa & 0x1000) ? (*(uint16_t **)(script + 12))[(uint8_t)xa] : 0, ssXAVolume);
    ssXAVolume = 0x50;
}
/* SF3 unit: ss_xaattenuate | ssXAAttenuate */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B2694); names from the SF2 SYPHON.MAP. */

void ssXAAttenuate(uint32_t value)
{
    extern int16_t ssXAAttenuation;
    ssXAAttenuation = value;
}

/* SF3 unit: ss_xastop | ssXAStop */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B26A0); names from the SF2 SYPHON.MAP. */

void ssXAStop(void)
{
    extern void SysStopXA(void);
    SysStopXA();
}

/* SF3 unit: ss_xaset_timer | ssXASetTimer */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B26C0); names from the SF2 SYPHON.MAP. */

void ssXASetTimer(uint32_t frames)
{
    SysXASetFrameCB((uint16_t)frames);
}

/* SF3 unit: script_timer_set | ssTimerSet */
#include "sf3/script.h"

void ssTimerSet(uint16_t timer, int16_t value)
{
    ssCurrentScript->timers_10[timer] = value;
}

/* SF3 unit: script_do | ssDo */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssDo (8 bytes, same position after ssTimerSet): an empty command. */
void ssDo(void)
{
}
/* SF3 unit: script_night_vision | ssNightVision */
#include "sf3/script.h"

void CASRequestAction(int16_t index, uint32_t action);

void ssNightVision(uint16_t on)
{
    if (on) {
        CASRequestAction(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), 127);
    } else {
        CASRequestAction(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), 128);
    }
}


/* SF3 unit: script_fog_terrain | ssFogTerrain */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP has two identical 28-byte setters, ssFogTerrain
 * (gTerrainFog = gp+0x20) and ssFogObjects (gObjectFog = gp+0x1c). SF3 keeps
 * one; it stores to gp+0x20, so it is named ssFogTerrain/gTerrainFog. */
extern uint32_t gTerrainFog;

void ssFogTerrain(uint16_t near, uint32_t far)
{
    gTerrainFog = (far << 16) | near;
}

/* SF3 unit: script_scenery_op | ssSceneryOp */
#include "sf3/script.h"

/* ssSceneryId is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern int16_t ssSceneryId;

void ssSceneryOp(uint16_t operation, uint32_t value)
{
    if (ssSceneryId >= 0) {
        SysPostMessage(15, 2, (operation << 12) | value, ssSceneryId, 0, 0, 0, 0);
    }
}

/* SF3 unit: script_movie_play | ssMoviePlay */
#include "sf3/script.h"

void SysScriptPlayMovie(uint32_t movie, uint32_t flags);

void ssMoviePlay(uint16_t movie, uint32_t flags)
{
    SysScriptPlayMovie(movie, flags);
}

/* SF3 unit: script_sound_reverb | ssSndSetReverb */
#include "sf3/recovered.h"

void ssSndSetReverb(uint32_t depth, uint32_t value)
{
    SysSoundSetReverbDepth((uint16_t)depth, value);
}

/* SF3 unit: script_helicopter_attach_npc | ssHelicopterAttachNpc */
#include "sf3/script.h"

void ssHelicopterAttachNpc(uint16_t helicopter, uint32_t npc)
{
    SysPostMessage(18, 5, npc, helicopter, 0, 0, 0, 0);
}

/* SF3 unit: ss_on_screen_timer_stop | ssOnScreenTimerStop */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B29B0); names from the SF2 SYPHON.MAP. */

void ssOnScreenTimerStop(void)
{
    extern uint8_t gPlayerInfo[];
    extern void InterfaceCountdownAbort(SfAddress countdown);
    InterfaceCountdownAbort(*(SfAddress *)(gPlayerInfo + 0xF0));
}

/* SF3 unit: script_onscreen_timer_start | ssOnScreenTimerStart */
#include "sf3/script.h"

void LevelTimerEndCallback(void);
void InterfaceStartCountdown(uint32_t mode, int16_t time, uint32_t flags, void (*callback)(void));

void ssOnScreenTimerStart(int16_t time)
{
    InterfaceStartCountdown(0, time, 0, LevelTimerEndCallback);
}

/* SF3 unit: script_onscreen_timer_param | ssOnScreenTimerSetParameterAndDeath */
#include "sf3/script.h"

void ssOnScreenTimerSetParameterAndDeath(uint16_t parameter, uint32_t death)
{
    LevelTimerSetParameterAndDeath(parameter, death);
}

/* SF3 unit: script_npc_flashlight | ssNpcFlashlight */
#include "sf3/script.h"

/* recovered.h declares NPCFlashlightToggle(void); this call site passes the
 * object and the low byte of the requested state. */
typedef void (*SfNpcFlashlightToggleFn)(SfAddress gobj, uint8_t on);

void ssNpcFlashlight(int16_t index, uint8_t on)
{
    ((SfNpcFlashlightToggleFn)NPCFlashlightToggle)(SS_GOBJ(index), on);
}


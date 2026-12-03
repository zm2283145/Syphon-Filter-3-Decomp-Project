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



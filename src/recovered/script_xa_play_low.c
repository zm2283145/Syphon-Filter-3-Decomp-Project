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
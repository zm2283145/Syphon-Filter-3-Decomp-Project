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

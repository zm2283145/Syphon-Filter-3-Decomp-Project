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

#include "sf3/script.h"

/* ssScriptArray is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptArray[];

void ScriptDisable(SfAddress script);

void ssScriptDisable(uint16_t script)
{
    ScriptDisable(ssScriptArray[script]);
}

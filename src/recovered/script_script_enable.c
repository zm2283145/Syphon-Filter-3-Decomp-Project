#include "sf3/script.h"

/* ssScriptArray is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptArray[];

void ScriptEnable(SfAddress script);

void ssScriptEnable(uint16_t script)
{
    ScriptEnable(ssScriptArray[script]);
}

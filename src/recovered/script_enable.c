#include "sf3/recovered.h"

/* ssScriptList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptList;

SfListNode *FindScriptEntry(uint32_t script);
void iScriptEvent(uint32_t script, uint32_t event, uint32_t data);

void ScriptEnable(uint32_t script)
{
    if (FindScriptEntry(script) == NULL) {
        EGSListAdd(&ssScriptList, script);
        iScriptEvent(script, 1, 0);
    }
}

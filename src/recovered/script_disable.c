#include "sf3/recovered.h"

/* ssScriptList and ssScriptListChanged are SF2 prototype SYPHON.MAP counterpart names. */
extern SfAddress ssScriptList;
extern uint8_t ssScriptListChanged;

SfListNode *FindScriptEntry(uint32_t script);
void iScriptEvent(uint32_t script, uint32_t event, uint32_t data);

void ScriptDisable(uint32_t script)
{
    SfListNode *node = FindScriptEntry(script);

    if (node != NULL) {
        EGSListRemove(&ssScriptList, node);
        ssScriptListChanged = 1;
        iScriptEvent(script, 2, 0);
    }
}

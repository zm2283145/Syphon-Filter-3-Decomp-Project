#include "sf3/recovered.h"

/* ssScriptList and ssScriptListChanged are SF2 prototype SYPHON.MAP counterpart names. */
extern SfAddress ssScriptList;
extern uint8_t ssScriptListChanged;

void iScriptEvent(uint32_t script, uint32_t event, uint32_t data);

void ScriptEvent(uint32_t event, uint32_t data)
{
    SfListNode *node = (SfListNode *)(uintptr_t)ssScriptList;

    ssScriptListChanged = 0;
    while (node != NULL) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;

        iScriptEvent(node->value, event, data);
        if (ssScriptListChanged) {
            break;
        }
        node = next;
    }
}

#include "sf3/recovered.h"

/* ssScriptList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptList;

SfListNode *FindScriptEntry(uint32_t script)
{
    SfListNode *node;

    for (node = (SfListNode *)(uintptr_t)ssScriptList; node != NULL;
         node = (SfListNode *)(uintptr_t)node->next) {
        if (node->value == script) {
            return node;
        }
    }
    return NULL;
}

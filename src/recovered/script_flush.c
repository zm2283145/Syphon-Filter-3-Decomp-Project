#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_subtitle.c, SF2 retail 0x800B3A84); names from the SF2 SYPHON.MAP. */

void ScriptFlush(void)
{
    extern SfAddress ssScriptList;
    extern int32_t ssCurrentScript;
    SfListNode *node = (SfListNode *)ssScriptList;
    SfListNode *next;
    ssCurrentScript = 0;
    while (node != 0) {
        next = *(SfListNode **)((uint8_t *)node + 8);
        EGSListRemove(&ssScriptList, node);
        node = next;
    }
}

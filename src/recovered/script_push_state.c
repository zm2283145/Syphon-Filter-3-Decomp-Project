#include "sf3/script.h"

extern int32_t ssScriptStackDepth;
extern uint16_t ssCurrentEvent;
extern uint16_t ssEventStack[];
extern SfScriptView *ssScriptStack[];

void PushScriptState(SfScriptView *script, uint32_t event)
{
    int32_t depth = ssScriptStackDepth;
    SfScriptView *previous = ssCurrentScript;
    uint16_t previousEvent = ssCurrentEvent;
#ifdef SF_PS1_MATCHING
    register uint32_t scriptOffset __asm__("$4");
    register uint32_t eventOffset __asm__("$5");
#endif

    ssCurrentScript = script;
#ifdef SF_PS1_MATCHING
    scriptOffset = depth * sizeof(*ssScriptStack);
    eventOffset = depth * sizeof(*ssEventStack);
    /* Preserve the native stack-index registers without emitting instructions. */
    __asm__("" : : "r"(scriptOffset), "r"(eventOffset));
    *(uint16_t *)((uint8_t *)ssEventStack + eventOffset) = previousEvent;
    ssScriptStackDepth = depth + 1;
    *(SfScriptView **)((uint8_t *)ssScriptStack + scriptOffset) = previous;
#else
    ssEventStack[depth] = previousEvent;
    ssScriptStackDepth = depth + 1;
    ssScriptStack[depth] = previous;
#endif
    if ((uint16_t)event != 11)
        ssCurrentEvent = event;
}

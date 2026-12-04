#include "sf3/script.h"

/* Global names from the SF2 prototype SYPHON.MAP counterparts. */
extern int32_t ssScriptStackDepth;
extern uint16_t ssCurrentEvent;
extern uint16_t ssEventStack[];
extern SfScriptView *ssScriptStack[];
void PopScriptState(void)
{
 int32_t d = ssScriptStackDepth - 1; *(volatile int32_t*)&ssScriptStackDepth = d; *(volatile int32_t*)&ssScriptStackDepth = d;
 ssCurrentScript = ssScriptStack[d];
 ssCurrentEvent = ssEventStack[d];
}


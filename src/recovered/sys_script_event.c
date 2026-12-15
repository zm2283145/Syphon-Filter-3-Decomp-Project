#include "sf3/recovered.h"

void SysScriptEvent(SfSystemMessageSlotView *message)
{
    uint32_t event = message->argument0;
    ScriptEvent(event >> 16, event & 0xffffu);
}

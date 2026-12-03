#include "sf3/script.h"

void ssHelicopterAttachNpc(uint16_t helicopter, uint32_t npc)
{
    SysPostMessage(18, 5, npc, helicopter, 0, 0, 0, 0);
}

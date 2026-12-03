#include "sf3/script.h"

void NPCSetSurrenderFlag(uint32_t index, uint32_t value);

void ssNpcSurrender(uint16_t index, uint32_t value)
{
    NPCSetSurrenderFlag(index, value);
}

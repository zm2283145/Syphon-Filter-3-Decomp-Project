#include "sf3/script.h"

void NPCActivateImmediate(uint32_t index, uint32_t value);

void ssNpcActivateImmediate(uint16_t index, uint32_t value)
{
    NPCActivateImmediate(index, value);
}

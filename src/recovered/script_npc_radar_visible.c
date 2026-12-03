#include "sf3/script.h"

void NPCRadarAdd(uint32_t index, uint32_t value);

void ssNpcRadarVisible(uint16_t index, uint32_t value)
{
    NPCRadarAdd(index, value);
}

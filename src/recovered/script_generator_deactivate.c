#include "sf3/script.h"

void NPCGeneratorDeactivateNPCsImmediate(uint32_t index, uint32_t value);

void ssGeneratorDeactivate(uint16_t index, uint32_t value)
{
    NPCGeneratorDeactivateNPCsImmediate(index, value);
}

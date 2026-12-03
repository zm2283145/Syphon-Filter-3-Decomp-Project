#include "sf3/script.h"

void NPCEnableGenerator(uint32_t index, uint32_t value);

void ssGeneratorEnable(uint16_t index, uint32_t value)
{
    NPCEnableGenerator(index, value);
}

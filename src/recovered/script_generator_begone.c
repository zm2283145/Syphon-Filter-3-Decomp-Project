#include "sf3/script.h"


void NPCGeneratorDeactivateNPCsImmediate(uint32_t generator);

void ssGeneratorBegone(uint16_t generator)
{
    NPCDisableGenerator(generator);
    NPCGeneratorDeactivateNPCsImmediate(generator);
}


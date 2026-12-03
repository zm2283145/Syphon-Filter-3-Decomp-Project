#include "sf3/script.h"

uint32_t NPCGetGeneratorNumAlive(uint32_t index);

uint32_t ssGeneratorIsInactive(uint16_t generator)
{
    return NPCGetGeneratorNumAlive(generator) == 0;
}

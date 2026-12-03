#include "sf3/script.h"

uint32_t NPCGetGeneratorNumRemaining(uint32_t index);

uint32_t ssGeneratorIsEmpty(uint16_t generator)
{
    return NPCGetGeneratorNumRemaining(generator) == 0;
}

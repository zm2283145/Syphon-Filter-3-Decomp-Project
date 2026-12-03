#include "sf3/script.h"

void ssGeneratorDisable(uint16_t index, uint32_t value)
{
    ((void (*)(uint32_t, uint32_t))NPCDisableGenerator)(index, value);
}

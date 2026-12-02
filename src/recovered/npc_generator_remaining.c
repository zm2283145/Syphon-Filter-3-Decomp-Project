#include "sf3/recovered.h"

extern uint8_t *sf3_npc_generator_table;

uint32_t NPCGetGeneratorNumRemaining(uint32_t index)
{
    index = (index << 4) + (uint32_t)sf3_npc_generator_table;
    return *(uint32_t *)index & 0x7ff;
}

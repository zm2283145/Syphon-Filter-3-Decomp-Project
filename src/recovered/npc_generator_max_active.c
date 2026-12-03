#include "sf3/recovered.h"

extern uint8_t *sf3_npc_generator_table;

void NPCSetGeneratorMaxActive(uint32_t index, uint32_t maximum)
{
    uint32_t mask = 0xffffc7ff;
    uint32_t base = (uint32_t)sf3_npc_generator_table;
    index = (index << 4) + base;
    *(uint32_t *)index = (*(uint32_t *)index & mask) | ((maximum & 7) << 11);
}

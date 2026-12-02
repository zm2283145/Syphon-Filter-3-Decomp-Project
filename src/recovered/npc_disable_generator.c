#include "sf3/recovered.h"

/* The table role and record stride are observed; its original name is unknown. */
extern uint8_t *sf3_npc_generator_table;

void NPCDisableGenerator(uint32_t index)
{
    uint32_t mask = 0xffff7fff;
    uint32_t base = (uint32_t)sf3_npc_generator_table;
    index = (index << 4) + base;
    *(uint32_t *)index &= mask;
}

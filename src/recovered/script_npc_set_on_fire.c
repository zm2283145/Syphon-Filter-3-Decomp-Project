#include "sf3/script.h"

void NPCPutFireOnNPCMove(uint32_t index, uint32_t value);

void ssNpcSetOnFire(uint16_t index, uint32_t value)
{
    NPCPutFireOnNPCMove(index, value);
}

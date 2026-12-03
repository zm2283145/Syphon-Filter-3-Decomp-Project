#include "sf3/recovered.h"

extern uint32_t PlayerFootCB(int16_t first, uint32_t second, uint32_t third, uint32_t right);

uint32_t PlayerRightFootCASAnimCB(int16_t first, uint32_t second, uint32_t third)
{
    return PlayerFootCB(first, second, third, 1u);
}

uint32_t PlayerLeftFootCASAnimCB(int16_t first, uint32_t second, uint32_t third)
{
    return PlayerFootCB(first, second, third, 0u);
}
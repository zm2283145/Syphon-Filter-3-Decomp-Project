#include "sf3/script.h"

void NPCChangeWeapon(uint32_t index, uint32_t value);

void ssNpcChangeWeapon(uint16_t index, uint32_t value)
{
    NPCChangeWeapon(index, value);
}

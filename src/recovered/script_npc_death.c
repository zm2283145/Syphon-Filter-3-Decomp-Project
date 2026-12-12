#include "sf3/script.h"

void DamageGOBJ(int16_t source, int16_t weapon, int16_t target, int16_t damage, int16_t type);

void ssNpcDeath(int16_t index, int16_t type)
{
    DamageGOBJ(-1, -1, index, 32000, type);
}

#include "sf3/script.h"

void DamageGOBJ(int32_t source, int32_t weapon, int16_t target, int16_t damage, int16_t type);

void ssGobjDamage(int16_t index, int32_t damage)
{
    DamageGOBJ(-1, -1, index, damage == 666 ? -2 : (int16_t)damage, 16);
}

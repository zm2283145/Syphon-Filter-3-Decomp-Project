#include "sf3/script.h"

void ssNpcFakeChangeWeapon(int16_t index, uint8_t weapon)
{
    *(uint8_t *)(uintptr_t)SS_GOBJ(index) = weapon;
}

#include "sf3/script.h"

void ssNpcFakeSetTarget(int16_t index, int16_t target)
{
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(uintptr_t)(SS_GOBJ(index) + 2u) * 76 + 0x4a) = target;
}

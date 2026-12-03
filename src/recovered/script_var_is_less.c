#include "sf3/script.h"

uint32_t ssVarIsLessThan(uint32_t var, uint32_t value)
{
    return ssVarGet(var) < value;
}

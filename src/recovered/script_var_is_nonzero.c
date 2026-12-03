#include "sf3/script.h"

uint32_t ssVarIsNonZero(uint32_t var)
{
    return ssVarGet(var) != 0;
}

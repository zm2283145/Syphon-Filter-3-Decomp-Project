#include <stdint.h>

int32_t SF3ObjLitAllowsPrimaryMode(int32_t mode)
{
    int32_t allowed = 0;

    if (mode != 99 && mode != 57)
        allowed = mode != 62;
    return allowed;
}

int32_t SF3ObjLitAllowsSecondaryMode(int32_t mode)
{
    int32_t allowed = 0;

    if ((uint32_t)mode - 59u >= 2u)
        allowed = mode != 53;
    return allowed;
}

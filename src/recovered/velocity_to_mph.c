#include "sf3/recovered.h"

int32_t GameVelocityToMilesPerHour(int32_t value)
{
    return ((value / 4096) * 72000) / 168960;
}

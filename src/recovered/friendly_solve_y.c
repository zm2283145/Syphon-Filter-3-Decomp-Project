#include "sf3/recovered.h"

int32_t iFriendlySolveForYOn2dLine(int32_t x1, int32_t y1, int32_t dx, int32_t dy, int32_t x)
{
    int32_t delta = x - x1;

    if (dx != 0) {
        return y1 + dy * delta / dx;
    }
    return 0;
}

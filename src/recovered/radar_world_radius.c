#include "sf3/recovered.h"

int32_t InterfaceSetRadarWorldRadius(int32_t radius)
{
    int32_t divisor = (int32_t)((uint32_t)radius << 5);
    int32_t horizontal, vertical;
    horizontal = 98304 / divisor;
    vertical = -81920 / divisor;
    sf3_radar_scale[0] = (int16_t)horizontal;
    sf3_radar_scale[1] = (int16_t)vertical;
    return vertical;
}

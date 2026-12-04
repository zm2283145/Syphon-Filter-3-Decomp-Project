#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_projection_angle_to_distance.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

uint32_t EGSDisplayProjectionAngleToDistance(int angle, int *distance)
{
    uint16_t width, height;
    int32_t tangent;
    uint32_t error;
    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution(&width, &height);
    if ((error = EGSMath_ValueTan(angle / 2, &tangent)) != 0)
        return error;
    *distance = EGSMathFIXDiv((short)width / 2, tangent);
    return 0;
}

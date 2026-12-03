#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egscamera_set_projection_angle.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSCameraSetProjectionAngle(char *camera, int angle)
{
    extern int EGSDisplayProjectionAngleToDistance(int, int *);
    int distance;
    int error;
    if ((error = EGSDisplayProjectionAngleToDistance(angle, &distance)) != 0)
        return error;
    *(short *)(camera + 4) = distance;
    return 0;
}

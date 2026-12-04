#include <stdint.h>
#include <stddef.h>

/* Adapted from SF1 camera_calls.c: SF3 compacts gCameraList when a camera
 * is deactivated. Names from the SF2 prototype SYPHON.MAP. */
extern uint32_t gCameraList[2];

int CameraActivate(char *camera, unsigned char enabled)
{
    unsigned char result = 1;
    int slot, next;
    if (enabled == 1)
        CameraActivate(camera, 0);
    if (camera == NULL)
        result = 0;
    else {
        for (slot = 0; slot < 2; ++slot) {
            if (enabled == 1) {
                if (gCameraList[slot] == 0) {
                    gCameraList[slot] = (uint32_t)camera;
                    break;
                }
            } else if (gCameraList[slot] == (uint32_t)camera) {
                gCameraList[slot] = 0;
                for (next = slot + 1; next < 2; next++)
                    gCameraList[next - 1] = gCameraList[next];
                gCameraList[1] = 0;
                break;
            }
        }
        if (slot >= 2)
            result = 0;
    }
    return result;
}
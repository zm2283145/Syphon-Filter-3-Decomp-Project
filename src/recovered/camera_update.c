#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_camera_update.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void CameraUpdate(void)
{
    extern int gCameraList[2];
    extern void cameraUpdate(int);
    int i;
    for (i = 0; i < 2; i++) {
        if (gCameraList[i])
            cameraUpdate(gCameraList[i]);
    }
}

#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_camera_restore_after_display.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void CameraRestoreAfterDisplay(void)
{
    extern char **gCameraList[2];
    extern int gCameraOriginalProjections[];
    extern struct { int w[8]; } gCameraOriginalMatrices[];
    extern void EGSFrameSetMatrix(int, int, void *);
    int i;
    for (i = 0; i < 2; i++) {
        if (gCameraList[i]) {
            EGSFrameSetMatrix(*(int *)*gCameraList[i], 0, &gCameraOriginalMatrices[i]);
            *(short *)(*gCameraList[i] + 4) = gCameraOriginalProjections[i];
        }
    }
}

#include <stdint.h>
#include <stddef.h>

/* Ported from SF2 src/recovered/sf2_i_camera_update_frame_info.c; names
 * from the SF2 SYPHON.MAP. */
void iCameraUpdateFrameInfo(int *camera)
{
    extern void iCameraTransformPointByUprightFrame(int *, int, int *);
    extern void updateBasicMoveInfo(int *, int *, int);
    extern int EGSFrameGetOrientation(void *, void *, int *);
    int point[4];
    if (camera[0]) {
        iCameraTransformPointByUprightFrame(camera + 29, camera[0], point);
        updateBasicMoveInfo(camera + 1, point, 1);
        EGSFrameGetOrientation((void *)camera[0], 0, camera + 25);
    }
}
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_game_camera_no_cut.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iGameCameraNoCut(int camera)
{
    extern void iGameCameraUpdateTargetOffsetAngle(int);
    extern void iGameCameraUpdateTargetCircleAngle(int);
    extern void iGameCameraUpdateTargetOffset(int);
    extern void iGameCameraCalculateWorldRelativeOffset(int);
    extern void iGameCameraUpdateTargetBasePosition(int);
    extern void iGameCameraUpdateTargetLookAtPoint(int);
    iGameCameraUpdateTargetOffsetAngle(camera);
    iGameCameraUpdateTargetCircleAngle(camera);
    iGameCameraUpdateTargetOffset(camera);
    iGameCameraCalculateWorldRelativeOffset(camera);
    iGameCameraUpdateTargetBasePosition(camera);
    iGameCameraUpdateTargetLookAtPoint(camera);
}

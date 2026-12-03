#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_mode_get_default_watch_offset.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraModeGetDefaultWatchOffset(int camera, int unused, int offset)
{
    extern int iGameCameraGetGobjFromFrameNumber(int, int);
    extern void GameCameraGobjGetDefaultFrameOffset(int, int, int);
    GameCameraGobjGetDefaultFrameOffset(camera, iGameCameraGetGobjFromFrameNumber(camera, 1), offset);
}

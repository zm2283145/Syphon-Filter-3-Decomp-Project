#include <stdint.h>
#include <stddef.h>

/* Adapted from SF1 camera_calls.c to SF3's per-camera signature; names from
 * the SF2 prototype SYPHON.MAP. The activation object lives at +0xdc. */
extern int GameCameraSetMode(char *camera, int mode, int object, int a3, int a4, int a5, int a6, int a7, int a8);
extern int CameraActivate(char *camera, unsigned char enable);

int GameCameraActivate(char *camera, unsigned char enable, int object)
{
    int result;
    if (enable) {
        if (object == 0) {
            result = *(int *)(camera + 0xdc);
            if (result == 0)
                goto finished;
        } else
            *(int *)(camera + 0xdc) = object;
        GameCameraSetMode(camera, 0, object, 0, 0, 0, 0, 1, 1);
    }
    result = CameraActivate(camera, enable);
finished:
    return result;
}
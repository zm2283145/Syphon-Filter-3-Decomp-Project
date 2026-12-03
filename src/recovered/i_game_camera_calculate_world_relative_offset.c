#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_game_camera_calculate_world_relative_offset.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iGameCameraCalculateWorldRelativeOffset(char *camera)
{
    struct vec4 { int w[4]; };
    extern void iGameCameraVector_CameraRelativeToWorldRelative(char *, struct vec4 *, char *);
    struct vec4 offset;
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x28c) == 0)
        offset.w[0] = *(int *)(mode + 0x294);
    else
        offset = *(struct vec4 *)(mode + 0x294);
    iGameCameraVector_CameraRelativeToWorldRelative(camera, &offset, camera + 0x129c);
}

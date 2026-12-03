#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_get_target_position.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraGetTargetPosition(char *camera, int *position)
{
    struct vec4 { int w[4]; };
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x514) == 0)
        position[0] = *(int *)(mode + 0x54c);
    else
        *(struct vec4 *)position = *(struct vec4 *)(mode + 0x54c);
}

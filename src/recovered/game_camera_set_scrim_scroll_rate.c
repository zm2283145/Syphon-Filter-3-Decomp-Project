#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_set_scrim_scroll_rate.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraSetScrimScrollRate(char *camera, int rate)
{
    extern void iScrimRemoveVRAMScroll(char *);
    if (*(int *)(camera + 0x1328) > 0 || rate == 0)
        iScrimRemoveVRAMScroll(camera);
    *(int *)(camera + 0x1328) = -rate;
}

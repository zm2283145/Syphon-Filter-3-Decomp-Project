#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_target_camera_update.c with SF3 field offsets/constants (220->244, 1352->1408); names from the SF2 SYPHON.MAP. */

void iTargetCameraUpdate(uint8_t *player)
{
    extern void JoystickSetCamtrollerModeTarget(uint8_t *, int, uint8_t *, int);
    extern int JoystickSetMode(uint8_t *, int);
    uint8_t *cam = *(uint8_t **)(player + 32);
    int mode = *(int *)(*(uint8_t **)(cam + 244) + 8);
    short id;
    if (cam[1408] && (id = **(short **)(player + 20)) >= 0
        && (!gMultiPlayerFlag || (**(int **)(player + 20) & 0x800000)))
        JoystickSetCamtrollerModeTarget(player, 1, (uint8_t *)gGobjArray[id], 0);
    else
        JoystickSetCamtrollerModeTarget(player, 0, 0, 0);
    if (mode == 6)
        JoystickSetMode(*(uint8_t **)(*(uint8_t **)(player + 32) + 244), 6);
}

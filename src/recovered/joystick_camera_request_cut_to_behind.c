#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_joystick_camera_request_cut_to_behind.c with SF3 field offsets/constants (224->248); names from the SF2 SYPHON.MAP. */

void JoystickCameraRequestCutToBehind(char *joystick)
{
    extern void JoystickCameraRequestGetBehind(char *);
    GameCameraRequestCut(*(uint8_t **)(*(char **)(joystick + 0x20) + 0xf8));
    JoystickCameraRequestGetBehind(joystick);
}

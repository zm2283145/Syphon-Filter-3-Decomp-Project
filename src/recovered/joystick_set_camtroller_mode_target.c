#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_target.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeTarget(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 2, -1, enable ? joystick : 0, enable ? target : 0, 0, 0, 0, enable, arg);
}

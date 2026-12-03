#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_elevator.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeElevator(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 3, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

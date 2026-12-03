#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_death_fixed_position.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeDeathFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 16, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}
